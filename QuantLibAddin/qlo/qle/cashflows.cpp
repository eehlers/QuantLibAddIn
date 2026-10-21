/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#if defined(HAVE_CONFIG_H)
		#include <qlo/config.hpp>
#endif

#include <qlo/qle/cashflows.hpp>

#include <qle/indexes/fxindex.hpp>
#include <qle/indexes/equityindex.hpp>
#include <qle/indexes/bondindex.hpp>
#include <qle/indexes/interpolatediborindex.hpp>
#include <qle/cashflows/fxlinkedcashflow.hpp>
#include <qle/cashflows/floatingannuitycoupon.hpp>
#include <ql/cashflows/iborcoupon.hpp>
#include <ql/cashflows/couponpricer.hpp>
#include <qle/cashflows/floatingratefxlinkednotionalcoupon.hpp>
#include <qle/cashflows/fixedratefxlinkednotionalcoupon.hpp>
#include <qle/cashflows/overnightindexedcoupon.hpp>
#include <qle/cashflows/averageonindexedcoupon.hpp>
#include <qle/cashflows/averageonindexedcouponpricer.hpp>
#include <qle/cashflows/blackovernightindexedcouponpricer.hpp>
#include <qle/cashflows/blackaveragebmacouponpricer.hpp>
#include <qle/cashflows/subperiodscoupon.hpp>
#include <qle/cashflows/subperiodscouponpricer.hpp>
#include <qle/cashflows/brlcdicouponpricer.hpp>
#include <qle/cashflows/cmbcoupon.hpp>
#include <qle/cashflows/durationadjustedcmscoupon.hpp>
#include <qle/cashflows/durationadjustedcmscoupontsrpricer.hpp>
#include <qle/cashflows/equitycoupon.hpp>
#include <qle/cashflows/equitymargincoupon.hpp>
#include <qle/cashflows/trscashflow.hpp>
#include <qle/cashflows/bondtrscashflow.hpp>
#include <qle/cashflows/indexedcoupon.hpp>
#include <qle/cashflows/scaledcoupon.hpp>
#include <qle/cashflows/typedcashflow.hpp>
#include <qle/cashflows/zerofixedcoupon.hpp>
#include <qle/cashflows/cpicoupon.hpp>
#include <qle/cashflows/cpicouponpricer.hpp>
#include <qle/cashflows/iborfracoupon.hpp>
#include <qle/cashflows/interpolatediborcoupon.hpp>
#include <qle/cashflows/interpolatediborcouponpricer.hpp>
#include <qle/cashflows/quantocouponpricer.hpp>
#include <qle/cashflows/rangeaccrualcouponpricer.hpp>
#include <qle/cashflows/cashflows.hpp>
#include <qle/utilities/fairrate.hpp>
#include <qle/cashflows/commoditycashflow.hpp>
#include <qle/cashflows/nettedcommoditycashflow.hpp>
#include <qle/pricingengines/forwardenabledbondengine.hpp>
#include <qle/pricingengines/forwardriskyannuitystrike.hpp>
#include <qle/currencies/metals.hpp>
#include <qle/utilities/cashflows.hpp>
#include <qle/utilities/creditcurves.hpp>
#include <qle/utilities/inflation.hpp>
#include <qle/cashflows/yoyinflationcoupon.hpp>
#include <ql/cashflows/inflationcouponpricer.hpp>
#include <ql/cashflows/capflooredinflationcoupon.hpp>
#include <ql/instruments/inflationcapfloor.hpp>
#include <ql/indexes/inflationindex.hpp>
#include <qle/utilities/ratehelpers.hpp>
#include <qle/models/linearannuitymapping.hpp>
#include <ql/cashflows/floatingratecoupon.hpp>
#include <ql/cashflows/fixedratecoupon.hpp>
#include <ql/indexes/swapindex.hpp>
#include <ql/time/schedule.hpp>
#include <ql/termstructures/volatility/optionlet/optionletvolatilitystructure.hpp>
#include <ql/termstructures/volatility/swaption/swaptionvolstructure.hpp>
#include <ql/termstructures/volatility/equityfx/blackvoltermstructure.hpp>
#include <ql/utilities/null.hpp>

namespace QuantLibAddin {

		namespace {
				inline QuantLib::Real nullIfZero(QuantLib::Real x) { return x == 0.0 ? QuantLib::Null<QuantLib::Real>() : x; }
				inline std::vector<QuantLib::Real> orDefault(const std::vector<QuantLib::Real>& v, QuantLib::Real d) {
						return v.empty() ? std::vector<QuantLib::Real>(1, d) : v;
				}
		}

		FXLinkedCashFlowLeg::FXLinkedCashFlowLeg(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::vector<QuantLib::Date>& cashFlowDates,
						const std::vector<QuantLib::Date>& fixingDates,
						const std::vector<QuantLib::Real>& foreignAmounts,
						const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
						bool permanent)
		: Leg(properties, permanent)
		{
				QL_REQUIRE(cashFlowDates.size() == fixingDates.size() &&
									 cashFlowDates.size() == foreignAmounts.size(),
									 "CashFlowDates (" << cashFlowDates.size() <<
									 "), FixingDates (" << fixingDates.size() <<
									 ") and ForeignAmounts (" << foreignAmounts.size() <<
									 ") must have the same size");

				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg());
				for (QuantLib::Size i = 0; i < cashFlowDates.size(); ++i)
						libraryObject_->push_back(boost::shared_ptr<QuantLib::CashFlow>(
								new QuantExt::FXLinkedCashFlow(
										cashFlowDates[i], fixingDates[i], foreignAmounts[i], fxIndex)));
		}

		QleFloatingAnnuityLeg::QleFloatingAnnuityLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
				const boost::shared_ptr<QuantLib::Schedule>& schedule, const boost::shared_ptr<QuantLib::IborIndex>& index,
				QuantLib::Real nominal, QuantLib::Real annuity, const QuantLib::DayCounter& dayCounter,
				QuantLib::BusinessDayConvention paymentConvention, QuantLib::Spread spread, bool underflow, bool permanent)
		: Leg(properties, permanent)
		{
				QL_REQUIRE(schedule->size() >= 2, "schedule needs at least two dates");
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg());
				boost::shared_ptr<QuantLib::Coupon> previous;
				for (QuantLib::Size i = 0; i + 1 < schedule->size(); ++i) {
						QuantLib::Date start = (*schedule)[i], end = (*schedule)[i + 1];
						QuantLib::Date pay = schedule->calendar().adjust(end, paymentConvention);
						boost::shared_ptr<QuantLib::Coupon> c;
						if (i == 0) {
								boost::shared_ptr<QuantLib::IborCoupon> ic(new QuantLib::IborCoupon(pay, nominal, start, end,
										index->fixingDays(), index, 1.0, spread, QuantLib::Date(), QuantLib::Date(), dayCounter));
								ic->setPricer(boost::make_shared<QuantLib::BlackIborCouponPricer>());
								c = ic;
						} else {
								c = boost::make_shared<QuantExt::FloatingAnnuityCoupon>(annuity, underflow, previous, pay, start, end,
										index->fixingDays(), index, 1.0, spread, QuantLib::Date(), QuantLib::Date(), dayCounter);
						}
						libraryObject_->push_back(c);
						previous = c;
				}
		}

		QleAverageFXLinkedCashFlowLeg::QleAverageFXLinkedCashFlowLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
				const QuantLib::Date& cashFlowDate, const std::vector<QuantLib::Date>& fixingDates,
				QuantLib::Real foreignAmount, const boost::shared_ptr<QuantExt::FxIndex>& fxIndex, bool inverted,
				bool permanent)
		: Leg(properties, permanent)
		{
				QL_REQUIRE(!fixingDates.empty(), "FixingDates must not be empty");
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(1,
						boost::make_shared<QuantExt::AverageFXLinkedCashFlow>(cashFlowDate, fixingDates, foreignAmount, fxIndex, inverted)));
		}

		FloatingRateFXLinkedNotionalLeg::FloatingRateFXLinkedNotionalLeg(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Leg& underlying,
						const std::vector<QuantLib::Date>& fxFixingDates,
						QuantLib::Real foreignAmount,
						const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
						bool permanent)
		: Leg(properties, permanent)
		{
				QL_REQUIRE(underlying.size() == fxFixingDates.size(),
									 "Underlying leg size (" << underlying.size() <<
									 ") and FxFixingDates size (" << fxFixingDates.size() <<
									 ") must be equal");

				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg());
				for (QuantLib::Size i = 0; i < underlying.size(); ++i) {
						boost::shared_ptr<QuantLib::FloatingRateCoupon> coupon =
								boost::dynamic_pointer_cast<QuantLib::FloatingRateCoupon>(underlying[i]);
						QL_REQUIRE(coupon, "underlying leg cashflow #" << i <<
											 " is not a floating rate coupon");
						libraryObject_->push_back(boost::shared_ptr<QuantLib::CashFlow>(
								new QuantExt::FloatingRateFXLinkedNotionalCoupon(
										fxFixingDates[i], foreignAmount, fxIndex, coupon)));
				}
		}

		QleOvernightLeg::QleOvernightLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																		 const boost::shared_ptr<QuantLib::Schedule>& schedule,
																		 const boost::shared_ptr<QuantLib::OvernightIndex>& index,
																		 const std::vector<QuantLib::Real>& nominals,
																		 const QuantLib::DayCounter& paymentDayCounter,
																		 QuantLib::BusinessDayConvention paymentConvention,
																		 const QuantLib::Calendar& paymentCalendar,
																		 QuantLib::Natural paymentLag,
																		 const std::vector<QuantLib::Real>& gearings,
																		 const std::vector<QuantLib::Real>& spreads,
																		 QuantLib::Natural lookbackDays,
																		 QuantLib::Natural rateCutoff,
																		 QuantLib::Natural fixingDays,
																		 const std::vector<QuantLib::Real>& caps,
																		 const std::vector<QuantLib::Real>& floors,
																		 bool nakedOption,
																		 bool localCapFloor,
																		 bool inArrears,
																		 bool telescopicValueDates,
																		 bool observationShift,
																		 bool permanent)
		: Leg(properties, permanent)
		{
				QuantExt::OvernightLeg leg(*schedule, index);
				leg.withNotionals(nominals)
						.withPaymentDayCounter(paymentDayCounter)
						.withPaymentAdjustment(paymentConvention)
						.withPaymentCalendar(paymentCalendar.empty() ? schedule->calendar() : paymentCalendar)
						.withPaymentLag(static_cast<int>(paymentLag))
						.withGearings(orDefault(gearings, 1.0))
						.withSpreads(orDefault(spreads, 0.0))
						.withLookback(lookbackDays * QuantLib::Days)
						.withRateCutoff(rateCutoff)
						.withFixingDays(fixingDays)
						.withNakedOption(nakedOption)
						.withLocalCapFloor(localCapFloor)
						.withInArrears(inArrears)
						.withTelescopicValueDates(telescopicValueDates)
						.withObservationShift(observationShift);
				if (!caps.empty()) leg.withCaps(caps);
				if (!floors.empty()) leg.withFloors(floors);
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(leg));
		}

		QleAverageONLeg::QleAverageONLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																		 const boost::shared_ptr<QuantLib::Schedule>& schedule,
																		 const boost::shared_ptr<QuantLib::OvernightIndex>& index,
																		 const std::vector<QuantLib::Real>& nominals,
																		 const QuantLib::DayCounter& paymentDayCounter,
																		 QuantLib::BusinessDayConvention paymentConvention,
																		 const QuantLib::Calendar& paymentCalendar,
																		 QuantLib::Natural paymentLag,
																		 const std::vector<QuantLib::Real>& gearings,
																		 const std::vector<QuantLib::Real>& spreads,
																		 QuantLib::Natural lookbackDays,
																		 QuantLib::Natural rateCutoff,
																		 QuantLib::Natural fixingDays,
																		 const std::vector<QuantLib::Real>& caps,
																		 const std::vector<QuantLib::Real>& floors,
																		 bool nakedOption,
																		 bool localCapFloor,
																		 bool inArrears,
																		 bool telescopicValueDates,
																		 bool observationShift,
																		 bool permanent)
		: Leg(properties, permanent)
		{
				QuantExt::AverageONLeg leg(*schedule, index);
				leg.withNotionals(nominals)
						.withPaymentDayCounter(paymentDayCounter)
						.withPaymentAdjustment(paymentConvention)
						.withPaymentCalendar(paymentCalendar.empty() ? schedule->calendar() : paymentCalendar)
						.withPaymentLag(static_cast<int>(paymentLag))
						.withGearings(orDefault(gearings, 1.0))
						.withSpreads(orDefault(spreads, 0.0))
						.withLookback(lookbackDays * QuantLib::Days)
						.withRateCutoff(rateCutoff)
						.withFixingDays(fixingDays)
						.withNakedOption(nakedOption)
						.withLocalCapFloor(localCapFloor)
						.withInArrears(inArrears)
						.withTelescopicValueDates(telescopicValueDates)
						.withObservationShift(observationShift);
				if (!caps.empty()) leg.withCaps(caps);
				if (!floors.empty()) leg.withFloors(floors);
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(leg));
		}

		QleSubPeriodsLeg::QleSubPeriodsLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																			 const boost::shared_ptr<QuantLib::Schedule>& schedule,
																			 const boost::shared_ptr<QuantLib::IborIndex>& index,
																			 const std::vector<QuantLib::Real>& nominals,
																			 const QuantLib::DayCounter& paymentDayCounter,
																			 QuantLib::BusinessDayConvention paymentConvention,
																			 const std::string& type,
																			 const std::vector<QuantLib::Real>& gearings,
																			 const std::vector<QuantLib::Real>& spreads,
																			 const QuantLib::Calendar& paymentCalendar,
																			 QuantLib::Natural paymentLag,
																			 bool permanent)
		: Leg(properties, permanent)
		{
				QuantExt::SubPeriodsCoupon1::Type t;
				if (type == "Averaging") t = QuantExt::SubPeriodsCoupon1::Averaging;
				else if (type == "Compounding") t = QuantExt::SubPeriodsCoupon1::Compounding;
				else QL_FAIL("SubPeriods type '" << type << "' not recognised (Averaging, Compounding)");
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(
						QuantExt::SubPeriodsLeg1(*schedule, index)
								.withNotionals(nominals)
								.withPaymentDayCounter(paymentDayCounter)
								.withPaymentAdjustment(paymentConvention)
								.withType(t)
								.withGearings(orDefault(gearings, 1.0))
								.withSpreads(orDefault(spreads, 0.0))
								.withPaymentCalendar(paymentCalendar.empty() ? schedule->calendar() : paymentCalendar)
								.withPaymentLag(static_cast<int>(paymentLag))));
		}

		QleCmbLeg::QleCmbLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
												 const boost::shared_ptr<QuantLib::Schedule>& schedule,
												 const std::vector<boost::shared_ptr<QuantLib::Index> >& bondIndexes,
												 const std::vector<QuantLib::Real>& nominals,
												 const QuantLib::DayCounter& paymentDayCounter,
												 QuantLib::BusinessDayConvention paymentConvention,
												 const std::vector<QuantLib::Natural>& fixingDays,
												 const std::vector<QuantLib::Real>& gearings,
												 const std::vector<QuantLib::Real>& spreads,
												 bool permanent)
		: Leg(properties, permanent)
		{
				std::vector<boost::shared_ptr<QuantExt::ConstantMaturityBondIndex> > idx;
				for (QuantLib::Size i = 0; i < bondIndexes.size(); ++i) {
						boost::shared_ptr<QuantExt::ConstantMaturityBondIndex> b =
								boost::dynamic_pointer_cast<QuantExt::ConstantMaturityBondIndex>(bondIndexes[i]);
						QL_REQUIRE(b, "BondIndexes #" << i << " is not a ConstantMaturityBondIndex");
						idx.push_back(b);
				}
				if (idx.size() == 1 && schedule->size() > 2)
						idx.resize(schedule->size() - 1, idx[0]);
				// CmbLeg indexes all per-period vectors directly, so expand them to the number of periods
				QuantLib::Size n = idx.size();
				QL_REQUIRE(!nominals.empty(), "Nominals must not be empty");
				QuantLib::Natural fd0 = fixingDays.empty() ? idx[0]->fixingDays() : fixingDays.back();
				std::vector<QuantLib::Real> nom(n), gea(n), spr(n);
				std::vector<QuantLib::Natural> fds(n);
				for (QuantLib::Size i = 0; i < n; ++i) {
						nom[i] = i < nominals.size() ? nominals[i] : nominals.back();
						gea[i] = i < gearings.size() ? gearings[i] : (gearings.empty() ? 1.0 : gearings.back());
						spr[i] = i < spreads.size() ? spreads[i] : (spreads.empty() ? 0.0 : spreads.back());
						fds[i] = i < fixingDays.size() ? fixingDays[i] : fd0;
				}
				QuantExt::CmbLeg leg(*schedule, idx);
				leg.withNotionals(nom)
						.withPaymentCalendar(schedule->calendar())
						.withPaymentDayCounter(paymentDayCounter)
						.withPaymentAdjustment(paymentConvention)
						.withGearings(gea)
						.withSpreads(spr)
						.withFixingDays(fds);
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(leg));
		}

		QleDurationAdjustedCmsLeg::QleDurationAdjustedCmsLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																												 const boost::shared_ptr<QuantLib::Schedule>& schedule,
																												 const boost::shared_ptr<QuantLib::SwapIndex>& swapIndex,
																												 QuantLib::Size duration,
																												 const std::vector<QuantLib::Real>& nominals,
																												 const QuantLib::DayCounter& paymentDayCounter,
																												 QuantLib::BusinessDayConvention paymentConvention,
																												 const std::vector<QuantLib::Natural>& fixingDays,
																												 const std::vector<QuantLib::Real>& gearings,
																												 const std::vector<QuantLib::Real>& spreads,
																												 const std::vector<QuantLib::Real>& caps,
																												 const std::vector<QuantLib::Real>& floors,
																												 bool permanent)
		: Leg(properties, permanent)
		{
				QuantExt::DurationAdjustedCmsLeg leg(*schedule, swapIndex, duration);
				leg.withNotionals(nominals)
						.withPaymentDayCounter(paymentDayCounter)
						.withPaymentAdjustment(paymentConvention)
						.withGearings(orDefault(gearings, 1.0))
						.withSpreads(orDefault(spreads, 0.0));
				if (!fixingDays.empty()) leg.withFixingDays(fixingDays);
				if (!caps.empty()) leg.withCaps(caps);
				if (!floors.empty()) leg.withFloors(floors);
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(leg));
		}

		QleEquityLeg::QleEquityLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
															 const boost::shared_ptr<QuantLib::Schedule>& schedule,
															 const boost::shared_ptr<QuantExt::EquityIndex2>& equityIndex,
															 const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
															 const std::vector<QuantLib::Real>& notionals,
															 const QuantLib::DayCounter& paymentDayCounter,
															 QuantLib::BusinessDayConvention paymentConvention,
															 const std::string& returnType,
															 QuantLib::Real dividendFactor,
															 QuantLib::Real initialPrice,
															 QuantLib::Natural fixingDays,
															 bool notionalReset,
															 QuantLib::Real quantity,
															 bool permanent)
		: Leg(properties, permanent)
		{
				QuantExt::EquityLeg leg(*schedule, equityIndex, fxIndex);
				leg.withNotionals(notionals)
						.withPaymentDayCounter(paymentDayCounter)
						.withPaymentAdjustment(paymentConvention)
						.withReturnType(QuantExt::parseEquityReturnType(returnType))
						.withDividendFactor(dividendFactor)
						.withInitialPrice(nullIfZero(initialPrice))
						.withFixingDays(fixingDays)
						.withNotionalReset(notionalReset)
						.withQuantity(nullIfZero(quantity));
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(leg));
		}

		QleEquityMarginLeg::QleEquityMarginLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																					 const boost::shared_ptr<QuantLib::Schedule>& schedule,
																					 const boost::shared_ptr<QuantExt::EquityIndex2>& equityIndex,
																					 const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
																					 QuantLib::Real couponRate,
																					 QuantLib::Real marginFactor,
																					 const std::vector<QuantLib::Real>& notionals,
																					 const QuantLib::DayCounter& paymentDayCounter,
																					 QuantLib::BusinessDayConvention paymentConvention,
																					 bool totalReturn,
																					 QuantLib::Real dividendFactor,
																					 QuantLib::Real initialPrice,
																					 QuantLib::Natural fixingDays,
																					 bool notionalReset,
																					 QuantLib::Real quantity,
																					 QuantLib::Real multiplier,
																					 bool permanent)
		: Leg(properties, permanent)
		{
				QuantExt::EquityMarginLeg leg(*schedule, equityIndex, fxIndex);
				leg.withCouponRates(couponRate, paymentDayCounter)
						.withInitialMarginFactor(marginFactor)
						.withNotionals(notionals)
						.withPaymentLag(0)
						.withPaymentDayCounter(paymentDayCounter)
						.withPaymentAdjustment(paymentConvention)
						.withTotalReturn(totalReturn)
						.withDividendFactor(dividendFactor)
						.withInitialPrice(nullIfZero(initialPrice))
						.withFixingDays(fixingDays)
						.withNotionalReset(notionalReset)
						.withQuantity(nullIfZero(quantity))
						.withMultiplier(multiplier == 0.0 ? 1.0 : multiplier);
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(leg));
		}

		QleTRSLeg::QleTRSLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
												 const std::vector<QuantLib::Date>& valuationDates,
												 const std::vector<QuantLib::Date>& paymentDates,
												 QuantLib::Real notional,
												 const boost::shared_ptr<QuantLib::Index>& index,
												 const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
												 QuantLib::Real initialPrice,
												 bool bond,
												 bool permanent)
		: Leg(properties, permanent)
		{
				if (bond) {
						libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(
								QuantExt::BondTRSLeg(valuationDates, paymentDates, notional, index, fxIndex)
										.withInitialPrice(nullIfZero(initialPrice))));
				} else {
						libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(
								QuantExt::TRSLeg(valuationDates, paymentDates, notional, index, fxIndex)
										.withInitialPrice(nullIfZero(initialPrice))));
				}
		}

		QleIndexedCouponLeg::QleIndexedCouponLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																						 const QuantLib::Leg& underlying,
																						 QuantLib::Real quantity,
																						 const boost::shared_ptr<QuantLib::Index>& index,
																						 QuantLib::Real initialFixing,
																						 QuantLib::Size fixingDays,
																						 const QuantLib::Calendar& fixingCalendar,
																						 QuantLib::BusinessDayConvention fixingConvention,
																						 bool permanent)
		: Leg(properties, permanent)
		{
				QuantExt::IndexedCouponLeg leg(underlying, quantity, index);
				leg.withFixingDays(fixingDays)
						.withFixingCalendar(fixingCalendar)
						.withFixingConvention(fixingConvention);
				if (initialFixing != 0.0) leg.withInitialFixing(initialFixing);
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(leg));
		}

		QleScaledLeg::QleScaledLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
															 const QuantLib::Leg& underlying,
															 QuantLib::Real multiplier,
															 bool permanent)
		: Leg(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg());
				for (QuantLib::Size i = 0; i < underlying.size(); ++i) {
						boost::shared_ptr<QuantLib::Coupon> c = boost::dynamic_pointer_cast<QuantLib::Coupon>(underlying[i]);
						if (c)
								libraryObject_->push_back(boost::shared_ptr<QuantLib::CashFlow>(new QuantExt::ScaledCoupon(multiplier, c)));
						else
								libraryObject_->push_back(boost::shared_ptr<QuantLib::CashFlow>(new QuantExt::ScaledCashFlow(multiplier, underlying[i])));
				}
		}

		QleTypedCashFlowLeg::QleTypedCashFlowLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																						 const std::vector<QuantLib::Real>& amounts,
																						 const std::vector<QuantLib::Date>& dates,
																						 const std::string& type,
																						 bool permanent)
		: Leg(properties, permanent)
		{
				QL_REQUIRE(amounts.size() == dates.size(), "Amounts (" << amounts.size() << ") and Dates (" << dates.size() << ") must have the same size");
				typedef QuantExt::TypedCashFlow::Type T;
				T t;
				if (type == "Interest") t = T::Interest;
				else if (type == "Notional") t = T::Notional;
				else if (type == "Fee") t = T::Fee;
				else if (type == "Premium") t = T::Premium;
				else if (type == "Unspecified" || type.empty()) t = T::Unspecified;
				else QL_FAIL("TypedCashFlow type '" << type << "' not recognised (Interest, Notional, Fee, Premium, Unspecified)");
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg());
				for (QuantLib::Size i = 0; i < amounts.size(); ++i)
						libraryObject_->push_back(boost::shared_ptr<QuantLib::CashFlow>(new QuantExt::TypedCashFlow(amounts[i], dates[i], t)));
		}

		QleZeroFixedCouponLeg::QleZeroFixedCouponLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																								 const QuantLib::Date& paymentDate,
																								 QuantLib::Real notional,
																								 QuantLib::Real rate,
																								 const QuantLib::DayCounter& dayCounter,
																								 const std::vector<QuantLib::Date>& dates,
																								 QuantLib::Compounding compounding,
																								 bool subtractNotional,
																								 bool permanent)
		: Leg(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(1, boost::shared_ptr<QuantLib::CashFlow>(
						new QuantExt::ZeroFixedCoupon(paymentDate, notional, rate, dayCounter, dates, compounding, subtractNotional))));
		}

		QleIborFraCouponLeg::QleIborFraCouponLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																						 const QuantLib::Date& startDate,
																						 const QuantLib::Date& endDate,
																						 QuantLib::Real nominal,
																						 const boost::shared_ptr<QuantLib::IborIndex>& index,
																						 QuantLib::Real strikeRate,
																						 bool permanent)
		: Leg(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(1, boost::shared_ptr<QuantLib::CashFlow>(
						new QuantExt::IborFraCoupon(startDate, endDate, nominal, index, strikeRate))));
		}

		QleCPILeg::QleCPILeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
								const boost::shared_ptr<QuantLib::Schedule>& schedule,
								const boost::shared_ptr<QuantLib::Index>& index,
								const QuantLib::Handle<QuantLib::YieldTermStructure>& rateCurve,
								QuantLib::Real baseCPI,
								const QuantLib::Period& observationLag,
								QuantLib::Real notional,
								QuantLib::Real fixedRate,
								const QuantLib::DayCounter& paymentDayCounter,
								const std::string& interpolation,
								bool subtractInflationNominal,
								QuantLib::Real cap,
								QuantLib::Real floor,
								const QuantLib::Handle<QuantLib::CPIVolatilitySurface>& vol,
								bool bachelier,
								bool permanent)
		: Leg(properties, permanent)
		{
				boost::shared_ptr<QuantLib::ZeroInflationIndex> zi = boost::dynamic_pointer_cast<QuantLib::ZeroInflationIndex>(index);
				QL_REQUIRE(zi, "index is not a ZeroInflationIndex");
				QuantLib::CPI::InterpolationType it;
				if (interpolation == "Flat") it = QuantLib::CPI::Flat;
				else if (interpolation == "Linear") it = QuantLib::CPI::Linear;
				else if (interpolation == "AsIndex") it = QuantLib::CPI::AsIndex;
				else QL_FAIL("CPI interpolation '" << interpolation << "' not recognised (Flat, Linear, AsIndex)");
				QuantExt::CPILeg builder(*schedule, zi, rateCurve, baseCPI, observationLag);
				builder.withNotionals(notional).withFixedRates(fixedRate).withPaymentDayCounter(paymentDayCounter)
						.withObservationInterpolation(it).withSubtractInflationNominal(subtractInflationNominal);
				bool hasOption = cap != QuantLib::Null<QuantLib::Real>() || floor != QuantLib::Null<QuantLib::Real>();
				if (cap != QuantLib::Null<QuantLib::Real>()) builder.withCaps(cap).withFinalFlowCap(cap);
				if (floor != QuantLib::Null<QuantLib::Real>()) builder.withFloors(floor).withFinalFlowFloor(floor);
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(builder));
				if (hasOption) {
						QL_REQUIRE(!vol.empty(), "a CPI volatility surface is required when a cap or floor is given");
						boost::shared_ptr<QuantLib::InflationCouponPricer> cp;
						boost::shared_ptr<QuantExt::InflationCashFlowPricer> fp;
						if (bachelier) {
								cp.reset(new QuantExt::BachelierCPICouponPricer(vol, rateCurve));
								fp.reset(new QuantExt::BachelierCPICashFlowPricer(vol, rateCurve));
						} else {
								cp.reset(new QuantExt::BlackCPICouponPricer(vol, rateCurve));
								fp.reset(new QuantExt::BlackCPICashFlowPricer(vol, rateCurve));
						}
						for (QuantLib::Size i = 0; i < libraryObject_->size(); ++i) {
								if (auto cfc = boost::dynamic_pointer_cast<QuantExt::CappedFlooredCPICoupon>((*libraryObject_)[i]))
										cfc->setPricer(cp);
								else if (auto cff = boost::dynamic_pointer_cast<QuantExt::CappedFlooredCPICashFlow>((*libraryObject_)[i]))
										cff->setPricer(fp);
						}
				}
		}

		QleYoYInflationLeg::QleYoYInflationLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
				const boost::shared_ptr<QuantLib::Schedule>& schedule, const QuantLib::Calendar& paymentCalendar,
				const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Period& observationLag,
				const std::string& interpolation, const std::vector<QuantLib::Real>& notionals,
				const QuantLib::DayCounter& paymentDayCounter, QuantLib::BusinessDayConvention paymentAdjustment,
				QuantLib::Natural fixingDays, QuantLib::Real gearing, QuantLib::Real spread,
				QuantLib::Real cap, QuantLib::Real floor, const QuantLib::Handle<QuantLib::YieldTermStructure>& rateCurve,
				bool addInflationNotional, const QuantLib::Handle<QuantLib::YoYOptionletVolatilitySurface>& vol,
				const std::string& pricerType, bool permanent)
		: Leg(properties, permanent)
		{
				boost::shared_ptr<QuantLib::YoYInflationIndex> yi = boost::dynamic_pointer_cast<QuantLib::YoYInflationIndex>(index);
				QL_REQUIRE(yi, "index is not a YoYInflationIndex (see qleYoYInflationIndexWrapper)");
				QuantLib::CPI::InterpolationType it;
				if (interpolation == "Flat") it = QuantLib::CPI::Flat;
				else if (interpolation == "Linear") it = QuantLib::CPI::Linear;
				else if (interpolation == "AsIndex") it = QuantLib::CPI::AsIndex;
				else QL_FAIL("CPI interpolation '" << interpolation << "' not recognised (Flat, Linear, AsIndex)");
				QuantExt::yoyInflationLeg builder(*schedule, paymentCalendar, yi, observationLag, it);
				builder.withNotionals(notionals).withPaymentDayCounter(paymentDayCounter).withPaymentAdjustment(paymentAdjustment)
						.withFixingDays(fixingDays).withGearings(gearing).withSpreads(spread).withRateCurve(rateCurve)
						.withInflationNotional(addInflationNotional);
				bool hasOption = cap != QuantLib::Null<QuantLib::Real>() || floor != QuantLib::Null<QuantLib::Real>();
				if (cap != QuantLib::Null<QuantLib::Real>()) builder.withCaps(cap);
				if (floor != QuantLib::Null<QuantLib::Real>()) builder.withFloors(floor);
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg(builder));
				if (hasOption) {
						QL_REQUIRE(!vol.empty(), "a YoY optionlet volatility surface is required when a cap or floor is given");
						boost::shared_ptr<QuantLib::YoYInflationCouponPricer> pricer;
						if (pricerType == "Black")
								pricer.reset(new QuantLib::BlackYoYInflationCouponPricer(vol, rateCurve));
						else if (pricerType == "UnitDisplacedBlack")
								pricer.reset(new QuantLib::UnitDisplacedBlackYoYInflationCouponPricer(vol, rateCurve));
						else if (pricerType == "Bachelier")
								pricer.reset(new QuantLib::BachelierYoYInflationCouponPricer(vol, rateCurve));
						else
								QL_FAIL("YoY coupon pricer '" << pricerType << "' not recognised (Black, UnitDisplacedBlack, Bachelier)");
						for (QuantLib::Size i = 0; i < libraryObject_->size(); ++i) {
								if (auto c = boost::dynamic_pointer_cast<QuantLib::CappedFlooredYoYInflationCoupon>((*libraryObject_)[i]))
										c->setPricer(pricer);
						}
				}
		}

		QleYoYInflationCapFloor::QleYoYInflationCapFloor(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
				const std::string& capFloorType, const QuantLib::Leg& yoyLeg,
				const std::vector<QuantLib::Rate>& capRates, const std::vector<QuantLib::Rate>& floorRates, bool permanent)
		: Instrument(properties, permanent)
		{
				QuantLib::YoYInflationCapFloor::Type type;
				if (capFloorType == "Cap") type = QuantLib::YoYInflationCapFloor::Cap;
				else if (capFloorType == "Floor") type = QuantLib::YoYInflationCapFloor::Floor;
				else if (capFloorType == "Collar") type = QuantLib::YoYInflationCapFloor::Collar;
				else QL_FAIL("cap/floor type '" << capFloorType << "' not recognised (Cap, Floor, Collar)");
				libraryObject_ = boost::shared_ptr<QuantLib::Instrument>(
						new QuantLib::YoYInflationCapFloor(type, yoyLeg, capRates, floorRates));
		}

		QleInterpolatedIborLeg::QleInterpolatedIborLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																									 const boost::shared_ptr<QuantLib::Schedule>& schedule,
																									 const boost::shared_ptr<QuantExt::InterpolatedIborIndex>& index,
																									 QuantLib::Real nominal,
																									 const QuantLib::DayCounter& paymentDayCounter,
																									 QuantLib::BusinessDayConvention paymentConvention,
																									 QuantLib::Natural fixingDays,
																									 QuantLib::Real gearing,
																									 QuantLib::Real spread,
																									 bool inArrears,
																									 bool permanent)
		: Leg(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg());
				boost::shared_ptr<QuantLib::FloatingRateCouponPricer> pricer(new QuantExt::BlackInterpolatedIborCouponPricer());
				for (QuantLib::Size i = 1; i < schedule->size(); ++i) {
						QuantLib::Date start = schedule->date(i - 1), end = schedule->date(i);
						QuantLib::Date pay = schedule->calendar().adjust(end, paymentConvention);
						boost::shared_ptr<QuantExt::InterpolatedIborCoupon> c(new QuantExt::InterpolatedIborCoupon(
								pay, nominal, start, end, fixingDays, index, gearing, spread, start, end, paymentDayCounter, inArrears,
								QuantLib::Date(), index->shortIndex()));
						c->setPricer(pricer);
						libraryObject_->push_back(c);
				}
		}

		QleFixedRateFXLinkedNotionalLeg::QleFixedRateFXLinkedNotionalLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																																		 const QuantLib::Leg& underlying,
																																		 const std::vector<QuantLib::Date>& fxFixingDates,
																																		 QuantLib::Real foreignAmount,
																																		 const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
																																		 bool permanent)
		: Leg(properties, permanent)
		{
				QL_REQUIRE(underlying.size() == fxFixingDates.size(),
									 "Underlying leg size (" << underlying.size() << ") and FxFixingDates size (" << fxFixingDates.size() << ") must be equal");
				libraryObject_ = boost::shared_ptr<QuantLib::Leg>(new QuantLib::Leg());
				for (QuantLib::Size i = 0; i < underlying.size(); ++i) {
						boost::shared_ptr<QuantLib::FixedRateCoupon> c = boost::dynamic_pointer_cast<QuantLib::FixedRateCoupon>(underlying[i]);
						QL_REQUIRE(c, "underlying leg cashflow #" << i << " is not a fixed rate coupon");
						libraryObject_->push_back(boost::shared_ptr<QuantLib::CashFlow>(
								new QuantExt::FixedRateFXLinkedNotionalCoupon(fxFixingDates[i], foreignAmount, fxIndex, c)));
				}
		}

		// pricers

		QleOvernightIndexedCouponPricer::QleOvernightIndexedCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(new QuantExt::OvernightIndexedCouponPricer());
		}

		QleAverageONIndexedCouponPricer::QleAverageONIndexedCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																																		 const std::string& approximation, bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				QuantExt::AverageONIndexedCouponPricer::Approximation a;
				if (approximation == "Takada") a = QuantExt::AverageONIndexedCouponPricer::Takada;
				else if (approximation == "None") a = QuantExt::AverageONIndexedCouponPricer::None;
				else QL_FAIL("Approximation '" << approximation << "' not recognised (Takada, None)");
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(new QuantExt::AverageONIndexedCouponPricer(a));
		}

		QleBlackOvernightIndexedCouponPricer::QleBlackOvernightIndexedCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																																							 const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& vol,
																																							 bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(new QuantExt::BlackOvernightIndexedCouponPricer(vol));
		}

		QleBlackAverageONIndexedCouponPricer::QleBlackAverageONIndexedCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																																							 const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& vol,
																																							 bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(new QuantExt::BlackAverageONIndexedCouponPricer(vol));
		}

		QleBlackAverageBMACouponPricer::QleBlackAverageBMACouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																																	 const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& vol,
																																	 bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(new QuantExt::BlackAverageBMACouponPricer(vol));
		}

		QleSubPeriodsCouponPricer::QleSubPeriodsCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(new QuantExt::SubPeriodsCouponPricer1());
		}

		QleBRLCdiCouponPricer::QleBRLCdiCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(new QuantExt::BRLCdiCouponPricer());
		}

		QleCmbCouponPricer::QleCmbCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(new QuantExt::CmbCouponPricer());
		}

		QleBlackInterpolatedIborCouponPricer::QleBlackInterpolatedIborCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																																							 const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& vol,
																																							 const std::string& timingAdjustment,
																																							 const QuantLib::Handle<QuantLib::Quote>& correlation,
																																							 bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				QuantExt::BlackInterpolatedIborCouponPricer::TimingAdjustment ta;
				if (timingAdjustment == "Black76") ta = QuantExt::BlackInterpolatedIborCouponPricer::Black76;
				else if (timingAdjustment == "BivariateLognormal") ta = QuantExt::BlackInterpolatedIborCouponPricer::BivariateLognormal;
				else QL_FAIL("TimingAdjustment '" << timingAdjustment << "' not recognised (Black76, BivariateLognormal)");
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(new QuantExt::BlackInterpolatedIborCouponPricer(vol, ta, correlation));
		}

		QleBlackIborQuantoCouponPricer::QleBlackIborQuantoCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																																	 const QuantLib::Handle<QuantLib::BlackVolTermStructure>& fxVol,
																																	 const QuantLib::Handle<QuantLib::Quote>& correlation,
																																	 const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& capletVol,
																																	 bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(new QuantExt::BlackIborQuantoCouponPricer(fxVol, correlation, capletVol));
		}

		QleRangeAccrualPricerByCallSpread::QleRangeAccrualPricerByCallSpread(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																																				 const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& vol,
																																				 QuantLib::Real eps, bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(new QuantExt::RangeAccrualPricerByCallSpread(vol, eps));
		}

		QleDurationAdjustedCmsCouponTsrPricer::QleDurationAdjustedCmsCouponTsrPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																																								 const QuantLib::Handle<QuantLib::SwaptionVolatilityStructure>& vol,
																																								 const QuantLib::Handle<QuantLib::Quote>& meanReversion,
																																								 QuantLib::Real lowerBound,
																																								 QuantLib::Real upperBound,
																																								 bool permanent)
		: FloatingRateCouponPricer(properties, permanent) {
				boost::shared_ptr<QuantExt::AnnuityMappingBuilder> b(new QuantExt::LinearAnnuityMappingBuilder(meanReversion));
				libraryObject_ = boost::shared_ptr<QuantLib::FloatingRateCouponPricer>(
						new QuantExt::DurationAdjustedCmsCouponTsrPricer(vol, b, lowerBound, upperBound));
		}

		// utilities

		namespace {
				std::vector<QuantLib::Leg> qleToLegs(const std::vector<boost::shared_ptr<Leg> >& legPtrs) {
						std::vector<QuantLib::Leg> legs(legPtrs.size());
						boost::shared_ptr<QuantLib::Leg> qlLeg;
						for (QuantLib::Size i = 0; i < legPtrs.size(); ++i) {
								legPtrs[i]->getLibraryObject(qlLeg);
								legs[i] = *qlLeg;
						}
						return legs;
				}
				template <class T> boost::shared_ptr<T> qleCastIndex(const boost::shared_ptr<QuantLib::Index>& index, const char* what) {
						boost::shared_ptr<T> p = boost::dynamic_pointer_cast<T>(index);
						QL_REQUIRE(p, "index is not a " << what);
						return p;
				}
		}

		std::vector<QuantLib::Real> qleFairRate(const std::vector<boost::shared_ptr<Leg> >& legs, const std::vector<bool>& payer,
				const std::vector<QuantLib::Handle<QuantLib::YieldTermStructure>>& discountCurves, const std::vector<QuantLib::Real>& fxSpotToBase) {
				std::vector<QuantLib::Handle<QuantLib::YieldTermStructure> > curves = discountCurves;
				if (curves.size() == 1 && legs.size() > 1)
						curves.resize(legs.size(), discountCurves.front());
				std::pair<QuantLib::Real, QuantLib::Real> r = QuantExt::fairRate(qleToLegs(legs), payer, curves, fxSpotToBase);
				return {r.first, r.second};
		}

		std::vector<QuantLib::Real> qleFairRateFromNpvBps(QuantLib::Real fixedBps, QuantLib::Real floatingNpv, QuantLib::Real floatingSpreadNpv) {
				std::pair<QuantLib::Real, QuantLib::Real> r = QuantExt::fairRateFromNpvBps(fixedBps, floatingNpv, floatingSpreadNpv);
				return {r.first, r.second};
		}

		QuantLib::Real qleGetOisAtmLevel(const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Date& fixingDate, const QuantLib::Period& period) {
				return QuantExt::getOisAtmLevel(qleCastIndex<QuantLib::OvernightIndex>(index, "OvernightIndex"), fixingDate, period);
		}

		QuantLib::Real qleGetIndexRate(const QuantLib::Date& fixingDate, const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Period& period) {
				return QuantExt::getIndexRate(fixingDate, qleCastIndex<QuantLib::IborIndex>(index, "IborIndex"), period);
		}

		std::vector<QuantLib::Real> qleGetCreditCurveTimes(const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& curve) {
				return QuantExt::getCreditCurveTimes(curve);
		}

		QuantLib::Real qleInflationTime(const QuantLib::Date& date, const QuantLib::Handle<QuantLib::ZeroInflationTermStructure>& curve,
				bool indexIsInterpolated, const QuantLib::DayCounter& dayCounter) {
				QL_REQUIRE(!curve.empty(), "empty curve");
				return QuantExt::inflationTime(date, curve.currentLink(), indexIsInterpolated, dayCounter);
		}

		QuantLib::Real qleZeroInflationCpiFixing(const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Date& maturity,
				const QuantLib::Period& obsLag, bool interpolated) {
				return QuantExt::ZeroInflation::cpiFixing(qleCastIndex<QuantLib::ZeroInflationIndex>(index, "ZeroInflationIndex"), maturity, obsLag, interpolated);
		}

		QuantLib::Date qleZeroInflationFixingDate(const QuantLib::Date& date, const QuantLib::Period& obsLag, QuantLib::Frequency frequency, bool interpolated) {
				return QuantExt::ZeroInflation::fixingDate(date, obsLag, frequency, interpolated);
		}

		QuantLib::Date qleZeroInflationLastAvailableFixing(const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Date& asof,
				const QuantLib::Period& obsLag) {
				return QuantExt::ZeroInflation::lastAvailableFixing(*qleCastIndex<QuantLib::InflationIndex>(index, "InflationIndex"), asof, obsLag);
		}

		bool qleZeroInflationIsCPIVolSurfaceLogNormal(const QuantLib::Handle<QuantLib::CPIVolatilitySurface>& surface) {
				QL_REQUIRE(!surface.empty(), "empty surface");
				return QuantExt::ZeroInflation::isCPIVolSurfaceLogNormal(surface.currentLink());
		}

		QuantLib::Real qleInflationLinkedBondQuoteFactor(const boost::shared_ptr<QuantLib::Bond>& bond) {
				return QuantExt::inflationLinkedBondQuoteFactor(bond);
		}

		QuantLib::Date qleDetermineLatestRelevantDate(const std::vector<boost::shared_ptr<Leg> >& legs, const std::vector<bool>& includeIndexEstimationEndDate) {
				return QuantExt::determineLatestRelevantDate(qleToLegs(legs), includeIndexEstimationEndDate);
		}

		bool qleIsMetal(const QuantLib::Currency& currency) {
				return QuantExt::isMetal(currency);
		}

		std::vector<QuantLib::Real> qleBondForwardPrice(const boost::shared_ptr<QuantLib::Instrument>& instrument, const QuantLib::Date& forwardDate,
				const QuantLib::Date& settlementDate, bool conditionalOnSurvival) {
				std::pair<QuantLib::Real, QuantLib::Real> r = QuantExt::forwardPrice(instrument, forwardDate, settlementDate, conditionalOnSurvival);
				return {r.first, r.second};
		}

		QuantLib::Real qleBondForwardYield(const boost::shared_ptr<QuantLib::Instrument>& instrument, QuantLib::Real price, const QuantLib::DayCounter& dayCounter,
				QuantLib::Compounding compounding, QuantLib::Frequency frequency, const QuantLib::Date& forwardDate, const QuantLib::Date& settlementDate) {
				return QuantExt::yield(instrument, price, dayCounter, compounding, frequency, forwardDate, settlementDate);
		}

		QuantLib::Real qleBondForwardDuration(const boost::shared_ptr<QuantLib::Instrument>& instrument, QuantLib::Real yield, const QuantLib::DayCounter& dayCounter,
				QuantLib::Compounding compounding, QuantLib::Frequency frequency, QuantLib::Duration::Type type, const QuantLib::Date& forwardDate,
				const QuantLib::Date& settlementDate) {
				return QuantExt::duration(instrument, yield, dayCounter, compounding, frequency, type, forwardDate, settlementDate);
		}

		QuantLib::Real qleForwardRiskyAnnuityStrike(const QuantLib::Handle<QuantLib::YieldTermStructure>& discount, QuantLib::Real strike,
				const QuantLib::Date& exerciseDate, QuantLib::Real recovery, const boost::shared_ptr<QuantLib::CreditDefaultSwap>& swap) {
				QL_REQUIRE(swap, "empty CreditDefaultSwap");
				return QuantExt::forwardRiskyAnnuityStrike(discount, strike, exerciseDate, recovery, *swap);
		}

		std::vector<QuantLib::Date> qleCommodityPricingDates(const QuantLib::Date& start, const QuantLib::Date& end, const QuantLib::Calendar& pricingCalendar,
				bool excludeStart, bool includeEnd, bool useBusinessDays) {
				std::set<QuantLib::Date> s = QuantExt::pricingDates(start, end, pricingCalendar, excludeStart, includeEnd, useBusinessDays);
				return std::vector<QuantLib::Date>(s.begin(), s.end());
		}

		bool qleCommodityIsPricingDate(const QuantLib::Date& d, const QuantLib::Calendar& pricingCalendar, bool useBusinessDays) {
				return QuantExt::isPricingDate(d, pricingCalendar, useBusinessDays);
		}

		QuantLib::Real qleRoundWithPrecision(QuantLib::Real value, QuantLib::Natural precision, QuantLib::Natural preRoundPrecision) {
				return QuantExt::roundWithPrecision(value, precision, preRoundPrecision);
		}

		QuantLib::Real cashFlowsSumCashflows(const QuantLib::Leg& leg, const QuantLib::Date& startDate, const QuantLib::Date& endDate) {
				return QuantExt::CashFlows::sumCashflows(leg, startDate, endDate);
		}

		std::vector<QuantLib::Real> cashFlowsCouponRates(const QuantLib::Leg& leg) {
				return QuantExt::CashFlows::couponRates(leg);
		}

		std::vector<QuantLib::Real> cashFlowsCouponDcfRates(const QuantLib::Leg& leg) {
				return QuantExt::CashFlows::couponDcfRates(leg);
		}

		QuantLib::Real cashFlowsSpreadNpv(const QuantLib::Leg& leg,
																			const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve,
																			bool includeSettlementDateFlows,
																			const QuantLib::Date& settlementDate,
																			const QuantLib::Date& npvDate) {
				QL_REQUIRE(!discountCurve.empty(), "empty discount curve");
				return QuantExt::CashFlows::spreadNpv(leg, **discountCurve, includeSettlementDateFlows, settlementDate, npvDate);
		}

}
