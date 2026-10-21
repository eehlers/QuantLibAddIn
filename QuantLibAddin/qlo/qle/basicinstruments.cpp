/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

/*
 Copyright (C) 2026

 This file is part of QuantLib, a free-software/open-source library
 for financial quantitative analysts and developers - https://www.quantlib.org/

 QuantLib is free software: you can redistribute it and/or modify it
 under the terms of the QuantLib license.  You should have received a
 copy of the license along with this program; if not, please email
 <quantlib-dev@lists.sf.net>. The license is also available online at
 <https://www.quantlib.org/license.shtml>.

 This program is distributed in the hope that it will be useful, but WITHOUT
 ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 FOR A PARTICULAR PURPOSE.  See the license for more details.
*/

#ifdef HAVE_CONFIG_H
#include <qlo/config.hpp>
#endif

#include <qlo/qle/basicinstruments.hpp>
#include <ql/math/matrix.hpp>
#include <qle/instruments/cashflowresults.hpp>
#include <ql/time/period.hpp>
#include <sstream>

#include <ql/time/schedule.hpp>
#include <ql/indexes/iborindex.hpp>
#include <ql/indexes/bmaindex.hpp>
#include <ql/instruments/payoffs.hpp>
#include <ql/exercise.hpp>
#include <qle/indexes/fxindex.hpp>
#include <qle/indexes/ibor/brlcdi.hpp>
#include <qle/instruments/deposit.hpp>
#include <qle/instruments/fxforward.hpp>
#include <qle/instruments/payment.hpp>
#include <qle/instruments/cashposition.hpp>
#include <qle/instruments/nullinstrument.hpp>
#include <qle/instruments/equityforward.hpp>
#include <qle/instruments/commodityforward.hpp>
#include <qle/instruments/varianceswap.hpp>
#include <qle/instruments/vanillaforwardoption.hpp>
#include <qle/instruments/cashsettledeuropeanoption.hpp>
#include <qle/instruments/tenorbasisswap.hpp>
#include <qle/instruments/subperiodsswap.hpp>
#include <qle/instruments/crossccyswap.hpp>
#include <qle/instruments/crossccybasisswap.hpp>
#include <qle/instruments/crossccyfixfloatswap.hpp>
#include <qle/instruments/crossccybasismtmresetswap.hpp>
#include <qle/instruments/crossccyfixfloatmtmresetswap.hpp>
#include <qle/instruments/currencyswap.hpp>
#include <qle/instruments/swapoptimized.hpp>
#include <qle/instruments/fxforwardoptimized.hpp>
#include <qle/instruments/averageois.hpp>
#include <qle/instruments/fixedbmaswap.hpp>
#include <qle/instruments/brlcdiswap.hpp>

using boost::shared_ptr;

namespace QuantLibAddin {

		namespace {
				typedef shared_ptr<QuantLib::Instrument> InstPtr;
				template <class T> shared_ptr<T> castTo(const InstPtr& p, const char* what) {
						shared_ptr<T> r = boost::dynamic_pointer_cast<T>(p);
						QL_REQUIRE(r, "instrument is not a " << what);
						return r;
				}
		}

		QleDeposit::QleDeposit(const QleProps& properties, QuantLib::Real nominal, QuantLib::Rate rate,
													 const QuantLib::Period& tenor, QuantLib::Natural fixingDays,
													 const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention convention,
													 bool endOfMonth, const QuantLib::DayCounter& dayCounter, const QuantLib::Date& tradeDate,
													 bool isLong, const QuantLib::Period& forwardStart, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::Deposit(nominal, rate, tenor, fixingDays, calendar, convention,
																											 endOfMonth, dayCounter, tradeDate, isLong, forwardStart));
		}

		QleFxForward::QleFxForward(const QleProps& properties, QuantLib::Real nominal1,
															 const QuantLib::Currency& currency1, QuantLib::Real nominal2,
															 const QuantLib::Currency& currency2, const QuantLib::Date& maturityDate,
															 bool payCurrency1, bool isPhysicallySettled, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::FxForward(nominal1, currency1, nominal2, currency2, maturityDate,
																												 payCurrency1, isPhysicallySettled));
		}

		QlePayment::QlePayment(const QleProps& properties, QuantLib::Real amount, const QuantLib::Currency& currency,
													 const QuantLib::Date& date, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::Payment(amount, currency, date));
		}

		QlePaymentFx::QlePaymentFx(const QleProps& properties, QuantLib::Real amount, const QuantLib::Currency& currency,
													 const QuantLib::Date& date, const QuantLib::Currency& payCurrency,
													 const boost::shared_ptr<QuantExt::FxIndex>& fxIndex, const QuantLib::Date& fixingDate,
													 bool permanent)
		: Instrument(properties, permanent) {
				std::optional<QuantLib::Date> fd;
				if (fixingDate != QuantLib::Date())
						fd = fixingDate;
				libraryObject_ = InstPtr(new QuantExt::Payment(amount, currency, date, payCurrency, fxIndex, fd));
		}

		QleCashPosition::QleCashPosition(const QleProps& properties, QuantLib::Real amount, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CashPosition(amount));
		}

		QleNullInstrument::QleNullInstrument(const QleProps& properties, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::NullInstrument());
		}

		QleEquityForward::QleEquityForward(const QleProps& properties, const std::string& name,
																			 const QuantLib::Currency& currency, QuantLib::Position::Type position,
																			 QuantLib::Real quantity, const QuantLib::Date& maturityDate,
																			 QuantLib::Real strike, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::EquityForward(name, currency, position, quantity, maturityDate, strike));
		}

		QleCommodityForward::QleCommodityForward(const QleProps& properties,
																						 const shared_ptr<QuantLib::Index>& index,
																						 const QuantLib::Currency& currency, QuantLib::Position::Type position,
																						 QuantLib::Real quantity, const QuantLib::Date& maturityDate,
																						 QuantLib::Real strike, bool physicallySettled, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CommodityForward(index, currency, position, quantity, maturityDate,
																																strike, physicallySettled));
		}

		QleVarianceSwap2::QleVarianceSwap2(const QleProps& properties, QuantLib::Position::Type position,
																			 QuantLib::Real strike, QuantLib::Real notional,
																			 const QuantLib::Date& startDate, const QuantLib::Date& maturityDate,
																			 const QuantLib::Calendar& calendar, bool addPastDividends,
																			 QuantLib::Real cap, QuantLib::Real floor, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::VarianceSwap2(position, strike, notional, startDate, maturityDate,
																														 calendar, addPastDividends, cap, floor));
		}

		QleVanillaForwardOption::QleVanillaForwardOption(const QleProps& properties,
																										 const shared_ptr<QuantLib::StrikedTypePayoff>& payoff,
																										 const shared_ptr<QuantLib::Exercise>& exercise,
																										 const QuantLib::Date& forwardDate,
																										 const QuantLib::Date& paymentDate, bool permanent)
		: Instrument(properties, permanent) {
				if (paymentDate == QuantLib::Date())
						libraryObject_ = InstPtr(new QuantExt::VanillaForwardOption(payoff, exercise, forwardDate));
				else
						libraryObject_ = InstPtr(new QuantExt::VanillaForwardOption(payoff, exercise, forwardDate, paymentDate));
		}

		QleCashSettledEuropeanOptionLag::QleCashSettledEuropeanOptionLag(const QleProps& properties, QuantLib::Option::Type type, QuantLib::Real strike,
				const QuantLib::Date& expiryDate, QuantLib::Natural paymentLag, const QuantLib::Calendar& paymentCalendar, QuantLib::BusinessDayConvention paymentConvention, bool automaticExercise, bool exercised, QuantLib::Real priceAtExercise, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CashSettledEuropeanOption(type, strike, expiryDate, paymentLag, paymentCalendar, paymentConvention,
						automaticExercise, nullptr, exercised, priceAtExercise));
		}

		QleCashSettledEuropeanOptionDigital::QleCashSettledEuropeanOptionDigital(const QleProps& properties, QuantLib::Option::Type type, QuantLib::Real strike,
				QuantLib::Real cashPayoff, const QuantLib::Date& expiryDate, const QuantLib::Date& paymentDate, bool automaticExercise, bool exercised, QuantLib::Real priceAtExercise, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CashSettledEuropeanOption(type, strike, cashPayoff, expiryDate, paymentDate, automaticExercise, nullptr,
						exercised, priceAtExercise));
		}

		QleCashSettledEuropeanOption::QleCashSettledEuropeanOption(const QleProps& properties,
																															 QuantLib::Option::Type type, QuantLib::Real strike,
																															 const QuantLib::Date& expiryDate,
																															 const QuantLib::Date& paymentDate,
																															 bool automaticExercise, bool exercised,
																															 QuantLib::Real priceAtExercise, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CashSettledEuropeanOption(
						type, strike, expiryDate, paymentDate, automaticExercise, nullptr, exercised, priceAtExercise));
		}

		QleTenorBasisSwap::QleTenorBasisSwap(const QleProps& properties, QuantLib::Real nominal,
																				 const QleSchedulePtr& paySchedule, const QleIborPtr& payIndex,
																				 QuantLib::Spread paySpread, const QleSchedulePtr& recSchedule,
																				 const QleIborPtr& recIndex, QuantLib::Spread recSpread,
																				 bool includeSpread, bool spreadOnRec,
																				 QuantExt::SubPeriodsCoupon1::Type type, bool payIsAveraged,
																				 bool recIsAveraged, bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::TenorBasisSwap(nominal, *paySchedule, payIndex, paySpread,
																															*recSchedule, recIndex, recSpread, includeSpread,
																															spreadOnRec, type, payIsAveraged, recIsAveraged));
		}

		QleTenorBasisSwapTenor::QleTenorBasisSwapTenor(const QleProps& properties, const QuantLib::Date& effectiveDate,
				QuantLib::Real nominal, const QuantLib::Period& swapTenor, const QleIborPtr& payIndex, QuantLib::Spread paySpread,
				const QuantLib::Period& payFrequency, const QleIborPtr& recIndex, QuantLib::Spread recSpread,
				const QuantLib::Period& recFrequency, QuantLib::DateGeneration::Rule rule, bool includeSpread,
				bool spreadOnRec, QuantExt::SubPeriodsCoupon1::Type type, bool payIsAveraged, bool recIsAveraged, bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::TenorBasisSwap(effectiveDate, nominal, swapTenor, payIndex, paySpread,
						payFrequency, recIndex, recSpread, recFrequency, rule, includeSpread, spreadOnRec, type, payIsAveraged,
						recIsAveraged));
		}

		QleSubPeriodsSwap::QleSubPeriodsSwap(const QleProps& properties, const QuantLib::Date& effectiveDate,
																				 QuantLib::Real nominal, const QuantLib::Period& swapTenor, bool isPayer,
																				 const QuantLib::Period& fixedTenor, QuantLib::Rate fixedRate,
																				 const QuantLib::Calendar& fixedCalendar,
																				 const QuantLib::DayCounter& fixedDayCount,
																				 QuantLib::BusinessDayConvention fixedConvention,
																				 const QuantLib::Period& floatPayTenor, const QleIborPtr& iborIndex,
																				 const QuantLib::DayCounter& floatingDayCount,
																				 QuantLib::DateGeneration::Rule rule,
																				 QuantExt::SubPeriodsCoupon1::Type type, bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::SubPeriodsSwap(effectiveDate, nominal, swapTenor, isPayer, fixedTenor,
																															fixedRate, fixedCalendar, fixedDayCount,
																															fixedConvention, floatPayTenor, iborIndex,
																															floatingDayCount, rule, type));
		}

		QleCrossCcySwap::QleCrossCcySwap(const QleProps& properties, const std::vector<shared_ptr<Leg> >& legPtrs,
																		 const std::vector<bool>& payer,
																		 const std::vector<QuantLib::Currency>& currencies, bool permanent)
		: Swap(properties, permanent) {
				QL_REQUIRE(legPtrs.size() == payer.size() && legPtrs.size() == currencies.size(),
									 "Legs (" << legPtrs.size() << "), Payer (" << payer.size() << ") and Currencies ("
														<< currencies.size() << ") must have the same size");
				std::vector<QuantLib::Leg> legs(legPtrs.size());
				shared_ptr<QuantLib::Leg> qlLeg;
				for (QuantLib::Size i = 0; i < legPtrs.size(); ++i) {
						legPtrs[i]->getLibraryObject(qlLeg);
						legs[i] = *qlLeg;
				}
				libraryObject_ = InstPtr(new QuantExt::CrossCcySwap(legs, payer, currencies));
		}

		QleCrossCcyBasisSwap::QleCrossCcyBasisSwap(const QleProps& properties, QuantLib::Real payNominal,
																							 const QuantLib::Currency& payCurrency,
																							 const QleSchedulePtr& paySchedule, const QleIborPtr& payIndex,
																							 QuantLib::Spread paySpread, QuantLib::Real payGearing,
																							 QuantLib::Real recNominal, const QuantLib::Currency& recCurrency,
																							 const QleSchedulePtr& recSchedule, const QleIborPtr& recIndex,
																							 QuantLib::Spread recSpread, QuantLib::Real recGearing,
																							 bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CrossCcyBasisSwap(payNominal, payCurrency, *paySchedule, payIndex,
																																 paySpread, payGearing, recNominal, recCurrency,
																																 *recSchedule, recIndex, recSpread, recGearing));
		}

		QleCrossCcyFixFloatSwap::QleCrossCcyFixFloatSwap(
				const QleProps& properties, bool payFixed, QuantLib::Real fixedNominal,
				const QuantLib::Currency& fixedCurrency, const QleSchedulePtr& fixedSchedule, QuantLib::Rate fixedRate,
				const QuantLib::DayCounter& fixedDayCount, QuantLib::BusinessDayConvention fixedPaymentBdc,
				QuantLib::Natural fixedPaymentLag, const QuantLib::Calendar& fixedPaymentCalendar,
				QuantLib::Real floatNominal, const QuantLib::Currency& floatCurrency, const QleSchedulePtr& floatSchedule,
				const QleIborPtr& floatIndex, QuantLib::Spread floatSpread, QuantLib::BusinessDayConvention floatPaymentBdc,
				QuantLib::Natural floatPaymentLag, const QuantLib::Calendar& floatPaymentCalendar, bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CrossCcyFixFloatSwap(
						payFixed ? QuantExt::CrossCcyFixFloatSwap::Payer : QuantExt::CrossCcyFixFloatSwap::Receiver,
						fixedNominal, fixedCurrency, *fixedSchedule, fixedRate, fixedDayCount, fixedPaymentBdc, fixedPaymentLag,
						fixedPaymentCalendar, floatNominal, floatCurrency, *floatSchedule, floatIndex, floatSpread,
						floatPaymentBdc, floatPaymentLag, floatPaymentCalendar));
		}

		QleCrossCcyBasisMtMResetSwap::QleCrossCcyBasisMtMResetSwap(
				const QleProps& properties, QuantLib::Real foreignNominal, const QuantLib::Currency& foreignCurrency,
				const QleSchedulePtr& foreignSchedule, const QleIborPtr& foreignIndex, QuantLib::Spread foreignSpread,
				const QuantLib::Currency& domesticCurrency, const QleSchedulePtr& domesticSchedule,
				const QleIborPtr& domesticIndex, QuantLib::Spread domesticSpread,
				const shared_ptr<QuantExt::FxIndex>& fxIndex, bool receiveDomestic, bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CrossCcyBasisMtMResetSwap(
						foreignNominal, foreignCurrency, *foreignSchedule, foreignIndex, foreignSpread, domesticCurrency,
						*domesticSchedule, domesticIndex, domesticSpread, fxIndex, receiveDomestic));
		}

		QleCrossCcyFixFloatMtMResetSwap::QleCrossCcyFixFloatMtMResetSwap(
				const QleProps& properties, QuantLib::Real nominal, const QuantLib::Currency& fixedCurrency,
				const QleSchedulePtr& fixedSchedule, QuantLib::Rate fixedRate, const QuantLib::DayCounter& fixedDayCount,
				QuantLib::BusinessDayConvention fixedPaymentBdc, QuantLib::Natural fixedPaymentLag,
				const QuantLib::Calendar& fixedPaymentCalendar, const QuantLib::Currency& floatCurrency,
				const QleSchedulePtr& floatSchedule, const QleIborPtr& floatIndex, QuantLib::Spread floatSpread,
				QuantLib::BusinessDayConvention floatPaymentBdc, QuantLib::Natural floatPaymentLag,
				const QuantLib::Calendar& floatPaymentCalendar, const shared_ptr<QuantExt::FxIndex>& fxIndex,
				bool resetsOnFloatLeg, bool receiveFixed, bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CrossCcyFixFloatMtMResetSwap(
						nominal, fixedCurrency, *fixedSchedule, fixedRate, fixedDayCount, fixedPaymentBdc, fixedPaymentLag,
						fixedPaymentCalendar, floatCurrency, *floatSchedule, floatIndex, floatSpread, floatPaymentBdc,
						floatPaymentLag, floatPaymentCalendar, fxIndex, resetsOnFloatLeg, receiveFixed));
		}

		QleVanillaCrossCurrencySwap::QleVanillaCrossCurrencySwap(const QleProps& properties, bool payFixed, const QuantLib::Currency& fixedCcy, QuantLib::Real fixedNominal,
						const QleSchedulePtr& fixedSchedule, QuantLib::Rate fixedRate, const QuantLib::DayCounter& fixedDayCount,
						const QuantLib::Currency& floatCcy, QuantLib::Real floatNominal, const QleSchedulePtr& floatSchedule,
						const QleIborPtr& iborIndex, QuantLib::Rate floatSpread,
						bool isPhysicallySettled, bool isResettable, bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::VanillaCrossCurrencySwap(payFixed, fixedCcy, fixedNominal, *fixedSchedule, fixedRate, fixedDayCount, floatCcy,
						floatNominal, *floatSchedule, iborIndex, floatSpread, QuantLib::ext::nullopt, isPhysicallySettled, isResettable));
		}

		QleCrossCurrencySwapFixFloat::QleCrossCurrencySwapFixFloat(const QleProps& properties, bool pay1, const QuantLib::Currency& ccy1, const std::vector<QuantLib::Real>& nominals1, const QleSchedulePtr& schedule1, const std::vector<QuantLib::Real>& fixedRates1, const QuantLib::DayCounter& dayCount1,
						const QuantLib::Currency& ccy2, const std::vector<QuantLib::Real>& nominals2, const QleSchedulePtr& schedule2, const QleIborPtr& index2, const std::vector<QuantLib::Real>& spreads2,
						bool isPhysicallySettled, bool isResettable, bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CrossCurrencySwap(pay1, ccy1, nominals1, *schedule1, fixedRates1, dayCount1, ccy2, nominals2, *schedule2,
						index2, spreads2, QuantLib::ext::nullopt, isPhysicallySettled, isResettable));
		}

		QleCrossCurrencySwapFixFix::QleCrossCurrencySwapFixFix(const QleProps& properties, bool pay1, const QuantLib::Currency& ccy1, const std::vector<QuantLib::Real>& nominals1, const QleSchedulePtr& schedule1, const std::vector<QuantLib::Real>& fixedRates1, const QuantLib::DayCounter& dayCount1,
						const QuantLib::Currency& ccy2, const std::vector<QuantLib::Real>& nominals2, const QleSchedulePtr& schedule2, const std::vector<QuantLib::Real>& fixedRates2, const QuantLib::DayCounter& dayCount2,
						bool isPhysicallySettled, bool isResettable, bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CrossCurrencySwap(pay1, ccy1, nominals1, *schedule1, fixedRates1, dayCount1, ccy2, nominals2, *schedule2,
						fixedRates2, dayCount2, QuantLib::ext::nullopt, isPhysicallySettled, isResettable));
		}

		QleCrossCurrencySwapFloatFloat::QleCrossCurrencySwapFloatFloat(const QleProps& properties, bool pay1, const QuantLib::Currency& ccy1, const std::vector<QuantLib::Real>& nominals1, const QleSchedulePtr& schedule1, const QleIborPtr& index1, const std::vector<QuantLib::Real>& spreads1,
						const QuantLib::Currency& ccy2, const std::vector<QuantLib::Real>& nominals2, const QleSchedulePtr& schedule2, const QleIborPtr& index2, const std::vector<QuantLib::Real>& spreads2,
						bool isPhysicallySettled, bool isResettable, bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CrossCurrencySwap(pay1, ccy1, nominals1, *schedule1, index1, spreads1, ccy2, nominals2, *schedule2,
						index2, spreads2, QuantLib::ext::nullopt, isPhysicallySettled, isResettable));
		}

		QleSwapOptimized::QleSwapOptimized(const QleProps& properties, const std::vector<shared_ptr<Leg> >& legPtrs,
						const std::vector<bool>& payer, const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve, bool permanent)
		: Instrument(properties, permanent) {
				QL_REQUIRE(legPtrs.size() == payer.size(), "Legs (" << legPtrs.size() << ") and Payer (" << payer.size() << ") must have the same size");
				std::vector<QuantLib::Leg> legs(legPtrs.size());
				shared_ptr<QuantLib::Leg> qlLeg;
				for (QuantLib::Size i = 0; i < legPtrs.size(); ++i) {
						legPtrs[i]->getLibraryObject(qlLeg);
						legs[i] = *qlLeg;
				}
				libraryObject_ = InstPtr(new QuantExt::SwapOptimized(legs, payer, discountCurve));
		}

		QleFxForwardOptimized::QleFxForwardOptimized(const QleProps& properties, QuantLib::Real nominal1, const QuantLib::Currency& currency1,
						QuantLib::Real nominal2, const QuantLib::Currency& currency2, const QuantLib::Date& maturityDate,
						bool payCurrency1, bool isPhysicallySettled, const QuantLib::Handle<QuantLib::YieldTermStructure>& curve1, const QuantLib::Handle<QuantLib::YieldTermStructure>& curve2,
						const QuantLib::Handle<QuantLib::Quote>& spotFx, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::FxForwardOptimized(nominal1, currency1, nominal2, currency2, maturityDate,
						payCurrency1, isPhysicallySettled, QuantLib::Date(), QuantLib::Currency(), QuantLib::Date(), nullptr,
						curve1, curve2, spotFx));
		}

		QleAverageOIS::QleAverageOIS(const QleProps& properties, bool payFixed, QuantLib::Real nominal,
																 const QleSchedulePtr& fixedSchedule, QuantLib::Rate fixedRate,
																 const QuantLib::DayCounter& fixedDayCounter,
																 QuantLib::BusinessDayConvention fixedPaymentBdc,
																 const QuantLib::Calendar& fixedPaymentCalendar, const QleSchedulePtr& onSchedule,
																 const shared_ptr<QuantLib::OvernightIndex>& overnightIndex,
																 QuantLib::BusinessDayConvention onPaymentBdc,
																 const QuantLib::Calendar& onPaymentCalendar, QuantLib::Natural rateCutoff,
																 QuantLib::Spread onSpread, QuantLib::Real onGearing, bool permanent)
		: Swap(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::AverageOIS(
						payFixed ? QuantExt::AverageOIS::Payer : QuantExt::AverageOIS::Receiver, nominal, *fixedSchedule,
						fixedRate, fixedDayCounter, fixedPaymentBdc, fixedPaymentCalendar, *onSchedule, overnightIndex,
						onPaymentBdc, onPaymentCalendar, rateCutoff, onSpread, onGearing));
		}

		QleFixedBMASwap::QleFixedBMASwap(const QleProps& properties, bool payFixed, QuantLib::Real nominal,
																		 const QleSchedulePtr& fixedSchedule, QuantLib::Rate fixedRate,
																		 const QuantLib::DayCounter& fixedDayCount, const QleSchedulePtr& bmaSchedule,
																		 const shared_ptr<QuantLib::Index>& bmaIndex,
																		 const QuantLib::DayCounter& bmaDayCount, bool permanent)
		: Swap(properties, permanent) {
				shared_ptr<QuantLib::BMAIndex> bma = boost::dynamic_pointer_cast<QuantLib::BMAIndex>(bmaIndex);
				QL_REQUIRE(bma, "index is not a BMAIndex");
				libraryObject_ = InstPtr(new QuantExt::FixedBMASwap(
						payFixed ? QuantExt::FixedBMASwap::Payer : QuantExt::FixedBMASwap::Receiver, nominal, *fixedSchedule,
						fixedRate, fixedDayCount, *bmaSchedule, bma, bmaDayCount));
		}

		QleBRLCdiSwap::QleBRLCdiSwap(const QleProps& properties, bool payFixed, QuantLib::Real nominal,
																 const QuantLib::Date& startDate, const QuantLib::Date& endDate,
																 QuantLib::Rate fixedRate,
																 const shared_ptr<QuantLib::OvernightIndex>& overnightIndex,
																 QuantLib::Spread spread, bool permanent)
		: Swap(properties, permanent) {
				shared_ptr<QuantExt::BRLCdi> cdi = boost::dynamic_pointer_cast<QuantExt::BRLCdi>(overnightIndex);
				QL_REQUIRE(cdi, "index is not a BRLCdi index");
				libraryObject_ = InstPtr(new QuantExt::BRLCdiSwap(payFixed ? QuantLib::Swap::Payer : QuantLib::Swap::Receiver,
																													nominal, startDate, endDate, fixedRate, cdi, spread));
		}

		std::vector<QuantLib::Date> qleDepositDates(const InstPtr& deposit) {
				shared_ptr<QuantExt::Deposit> d = castTo<QuantExt::Deposit>(deposit, "QuantExt Deposit");
				std::vector<QuantLib::Date> r;
				r.push_back(d->fixingDate());
				r.push_back(d->startDate());
				r.push_back(d->maturityDate());
				return r;
		}

		std::vector<QuantLib::Real> qleFxForwardNominals(const InstPtr& fxForward) {
				shared_ptr<QuantExt::FxForward> f = castTo<QuantExt::FxForward>(fxForward, "QuantExt FxForward");
				std::vector<QuantLib::Real> r;
				r.push_back(f->currency1Nominal());
				r.push_back(f->currency2Nominal());
				return r;
		}

		std::vector<QuantLib::Real> qleCashPositionAmount(const InstPtr& cashPosition) {
				shared_ptr<QuantExt::CashPosition> c = castTo<QuantExt::CashPosition>(cashPosition, "CashPosition");
				return std::vector<QuantLib::Real>(1, c->amount());
		}

		std::vector<QuantLib::Real> qleForwardQuantityStrike(const InstPtr& forward) {
				std::vector<QuantLib::Real> r;
				if (shared_ptr<QuantExt::EquityForward> e = boost::dynamic_pointer_cast<QuantExt::EquityForward>(forward)) {
						r.push_back(e->quantity());
						r.push_back(e->strike());
				} else {
						shared_ptr<QuantExt::CommodityForward> c =
								castTo<QuantExt::CommodityForward>(forward, "EquityForward or CommodityForward");
						r.push_back(c->quantity());
						r.push_back(c->strike());
				}
				return r;
		}

		namespace {
				typedef std::vector<ObjectHandler::property_t> Row;

				template <class T> bool vecRow(const QuantLib::ext::any& a, Row& r) {
						if (a.type() != typeid(std::vector<T>)) return false;
						const std::vector<T>& v = QuantLib::ext::any_cast<const std::vector<T>&>(a);
						for (std::size_t i = 0; i < v.size(); ++i) r.push_back(ObjectHandler::property_t(v[i]));
						return true;
				}

				bool vecDateRow(const QuantLib::ext::any& a, Row& r) {
						if (a.type() != typeid(std::vector<QuantLib::Date>)) return false;
						const std::vector<QuantLib::Date>& v = QuantLib::ext::any_cast<const std::vector<QuantLib::Date>&>(a);
						for (std::size_t i = 0; i < v.size(); ++i) r.push_back(ObjectHandler::property_t(long(v[i].serialNumber())));
						return true;
				}

				ObjectHandler::property_t num(QuantLib::Real x) {
						return x == QuantLib::Null<QuantLib::Real>() ? ObjectHandler::property_t(std::string()) : ObjectHandler::property_t(x);
				}

				ObjectHandler::property_t dt(const QuantLib::Date& d) {
						return d == QuantLib::Date() ? ObjectHandler::property_t(std::string()) : ObjectHandler::property_t(long(d.serialNumber()));
				}

				// one or more rows for one result: first column the name, then the values
				void resultRows(const std::string& name, const QuantLib::ext::any& a, std::vector<Row>& out) {
						Row r(1, ObjectHandler::property_t(name));
						if (a.type() == typeid(QuantLib::Real)) r.push_back(ObjectHandler::property_t(QuantLib::ext::any_cast<QuantLib::Real>(a)));
						else if (a.type() == typeid(float)) r.push_back(ObjectHandler::property_t(double(QuantLib::ext::any_cast<float>(a))));
						else if (a.type() == typeid(int)) r.push_back(ObjectHandler::property_t(long(QuantLib::ext::any_cast<int>(a))));
						else if (a.type() == typeid(long)) r.push_back(ObjectHandler::property_t(QuantLib::ext::any_cast<long>(a)));
						else if (a.type() == typeid(QuantLib::Size)) r.push_back(ObjectHandler::property_t(long(QuantLib::ext::any_cast<QuantLib::Size>(a))));
						else if (a.type() == typeid(bool)) r.push_back(ObjectHandler::property_t(QuantLib::ext::any_cast<bool>(a)));
						else if (a.type() == typeid(std::string)) r.push_back(ObjectHandler::property_t(QuantLib::ext::any_cast<std::string>(a)));
						else if (a.type() == typeid(QuantLib::Date)) r.push_back(ObjectHandler::property_t(long(QuantLib::ext::any_cast<QuantLib::Date>(a).serialNumber())));
						else if (a.type() == typeid(QuantLib::Period)) {
								std::ostringstream s; s << QuantLib::ext::any_cast<QuantLib::Period>(a);
								r.push_back(ObjectHandler::property_t(s.str()));
						} else if (a.type() == typeid(QuantLib::Currency)) r.push_back(ObjectHandler::property_t(QuantLib::ext::any_cast<QuantLib::Currency>(a).code()));
						else if (vecRow<QuantLib::Real>(a, r) || vecRow<std::string>(a, r) || vecRow<bool>(a, r) || vecDateRow(a, r)) {
						} else if (a.type() == typeid(std::vector<int>)) {
								const std::vector<int>& v = QuantLib::ext::any_cast<const std::vector<int>&>(a);
								for (std::size_t i = 0; i < v.size(); ++i) r.push_back(ObjectHandler::property_t(long(v[i])));
						} else if (a.type() == typeid(std::vector<QuantLib::Size>)) {
								const std::vector<QuantLib::Size>& v = QuantLib::ext::any_cast<const std::vector<QuantLib::Size>&>(a);
								for (std::size_t i = 0; i < v.size(); ++i) r.push_back(ObjectHandler::property_t(long(v[i])));
						} else if (a.type() == typeid(QuantLib::Array)) {
								const QuantLib::Array& v = QuantLib::ext::any_cast<const QuantLib::Array&>(a);
								for (std::size_t i = 0; i < v.size(); ++i) r.push_back(ObjectHandler::property_t(v[i]));
						} else if (a.type() == typeid(std::vector<QuantExt::CashFlowResults>)) {
								const std::vector<QuantExt::CashFlowResults>& v = QuantLib::ext::any_cast<const std::vector<QuantExt::CashFlowResults>&>(a);
								static const char* h[] = {"amount", "payDate", "currency", "legNumber", "type", "rate", "accrualPeriod",
										"accrualStartDate", "accrualEndDate", "fixingDate", "fixingValue", "notional", "discountFactor",
										"presentValue"};
								Row hr(1, ObjectHandler::property_t(name));
								for (std::size_t k = 0; k < sizeof(h) / sizeof(h[0]); ++k) hr.push_back(ObjectHandler::property_t(std::string(h[k])));
								out.push_back(hr);
								for (std::size_t i = 0; i < v.size(); ++i) {
										const QuantExt::CashFlowResults& c = v[i];
										Row ri(1, ObjectHandler::property_t(name + "[" + std::to_string(i) + "]"));
										ri.push_back(num(c.amount)); ri.push_back(dt(c.payDate));
										ri.push_back(ObjectHandler::property_t(c.currency)); ri.push_back(ObjectHandler::property_t(long(c.legNumber)));
										ri.push_back(ObjectHandler::property_t(c.type)); ri.push_back(num(c.rate)); ri.push_back(num(c.accrualPeriod));
										ri.push_back(dt(c.accrualStartDate)); ri.push_back(dt(c.accrualEndDate)); ri.push_back(dt(c.fixingDate));
										ri.push_back(num(c.fixingValue)); ri.push_back(num(c.notional)); ri.push_back(num(c.discountFactor));
										ri.push_back(num(c.presentValue));
										out.push_back(ri);
								}
								return;
						} else if (a.type() == typeid(QuantLib::Matrix)) {
								const QuantLib::Matrix& m = QuantLib::ext::any_cast<const QuantLib::Matrix&>(a);
								for (std::size_t i = 0; i < m.rows(); ++i) {
										Row ri(1, ObjectHandler::property_t(name + "[" + std::to_string(i) + "]"));
										for (std::size_t j = 0; j < m.columns(); ++j) ri.push_back(ObjectHandler::property_t(m[i][j]));
										out.push_back(ri);
								}
								return;
						} else r.push_back(ObjectHandler::property_t(std::string("<") + a.type().name() + ">"));
						out.push_back(r);
				}

				std::vector<Row> pad(std::vector<Row> rows) {
						std::size_t n = 2;
						for (std::size_t i = 0; i < rows.size(); ++i) n = std::max(n, rows[i].size());
						for (std::size_t i = 0; i < rows.size(); ++i) rows[i].resize(n, ObjectHandler::property_t(std::string()));
						return rows;
				}
		}

		std::vector<std::vector<ObjectHandler::property_t> > qleInstrumentAdditionalResults(
				const boost::shared_ptr<QuantLib::Instrument>& instrument) {
				const std::map<std::string, QuantLib::ext::any>& m = instrument->additionalResults();
				std::vector<Row> rows;
				for (std::map<std::string, QuantLib::ext::any>::const_iterator it = m.begin(); it != m.end(); ++it)
						resultRows(it->first, it->second, rows);
				QL_REQUIRE(!rows.empty(), "the pricing engine of this instrument publishes no additional results");
				return pad(rows);
		}

		std::vector<std::vector<ObjectHandler::property_t> > qleInstrumentAdditionalResult(
				const boost::shared_ptr<QuantLib::Instrument>& instrument, const std::string& name) {
				const std::map<std::string, QuantLib::ext::any>& m = instrument->additionalResults();
				std::map<std::string, QuantLib::ext::any>::const_iterator it = m.find(name);
				QL_REQUIRE(it != m.end(), "additional result '" << name << "' not found");
				std::vector<Row> rows;
				resultRows(it->first, it->second, rows);
				for (std::size_t i = 0; i < rows.size(); ++i) rows[i].erase(rows[i].begin());
				return pad(rows);
		}

}
