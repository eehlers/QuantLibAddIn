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

}
