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

#ifndef qla_qle_basicinstruments_hpp
#define qla_qle_basicinstruments_hpp

#include <qlo/baseinstruments.hpp>
#include <qlo/swap.hpp>
#include <qlo/leg.hpp>

#include <ql/currency.hpp>
#include <ql/quote.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <ql/position.hpp>
#include <ql/option.hpp>
#include <ql/time/date.hpp>
#include <ql/time/period.hpp>
#include <ql/time/calendar.hpp>
#include <ql/time/daycounter.hpp>
#include <ql/time/businessdayconvention.hpp>
#include <ql/time/dategenerationrule.hpp>
#include <qle/cashflows/subperiodscoupon.hpp>

#include <string>
#include <vector>

namespace QuantLib {
		class Schedule;
		class Index;
		class IborIndex;
		class OvernightIndex;
		class StrikedTypePayoff;
		class Exercise;
		class Instrument;
}

namespace QuantExt {
		class FxIndex;
}

namespace QuantLibAddin {

		typedef boost::shared_ptr<ObjectHandler::ValueObject> QleProps;
		typedef boost::shared_ptr<QuantLib::Schedule> QleSchedulePtr;
		typedef boost::shared_ptr<QuantLib::IborIndex> QleIborPtr;

		// simple instruments

		class QleDeposit : public Instrument {
			public:
				QleDeposit(const QleProps& properties, QuantLib::Real nominal, QuantLib::Rate rate,
									 const QuantLib::Period& tenor, QuantLib::Natural fixingDays, const QuantLib::Calendar& calendar,
									 QuantLib::BusinessDayConvention convention, bool endOfMonth, const QuantLib::DayCounter& dayCounter,
									 const QuantLib::Date& tradeDate, bool isLong, const QuantLib::Period& forwardStart, bool permanent);
		};

		class QleFxForward : public Instrument {
			public:
				QleFxForward(const QleProps& properties, QuantLib::Real nominal1, const QuantLib::Currency& currency1,
										 QuantLib::Real nominal2, const QuantLib::Currency& currency2, const QuantLib::Date& maturityDate,
										 bool payCurrency1, bool isPhysicallySettled, bool permanent);
		};

		class QlePayment : public Instrument {
			public:
				QlePayment(const QleProps& properties, QuantLib::Real amount, const QuantLib::Currency& currency,
									 const QuantLib::Date& date, bool permanent);
		};

		class QlePaymentFx : public Instrument {
			public:
				QlePaymentFx(const QleProps& properties, QuantLib::Real amount, const QuantLib::Currency& currency,
										 const QuantLib::Date& date, const QuantLib::Currency& payCurrency,
										 const boost::shared_ptr<QuantExt::FxIndex>& fxIndex, const QuantLib::Date& fixingDate, bool permanent);
		};

		class QleCashPosition : public Instrument {
			public:
				QleCashPosition(const QleProps& properties, QuantLib::Real amount, bool permanent);
		};

		class QleNullInstrument : public Instrument {
			public:
				QleNullInstrument(const QleProps& properties, bool permanent);
		};

		class QleEquityForward : public Instrument {
			public:
				QleEquityForward(const QleProps& properties, const std::string& name, const QuantLib::Currency& currency,
												 QuantLib::Position::Type position, QuantLib::Real quantity, const QuantLib::Date& maturityDate,
												 QuantLib::Real strike, bool permanent);
		};

		class QleCommodityForward : public Instrument {
			public:
				QleCommodityForward(const QleProps& properties, const boost::shared_ptr<QuantLib::Index>& index,
														const QuantLib::Currency& currency, QuantLib::Position::Type position,
														QuantLib::Real quantity, const QuantLib::Date& maturityDate, QuantLib::Real strike,
														bool physicallySettled, bool permanent);
		};

		class QleVarianceSwap2 : public Instrument {
			public:
				QleVarianceSwap2(const QleProps& properties, QuantLib::Position::Type position, QuantLib::Real strike,
												 QuantLib::Real notional, const QuantLib::Date& startDate, const QuantLib::Date& maturityDate,
												 const QuantLib::Calendar& calendar, bool addPastDividends, QuantLib::Real cap,
												 QuantLib::Real floor, bool permanent);
		};

		class QleVanillaForwardOption : public Instrument {
			public:
				QleVanillaForwardOption(const QleProps& properties,
																const boost::shared_ptr<QuantLib::StrikedTypePayoff>& payoff,
																const boost::shared_ptr<QuantLib::Exercise>& exercise,
																const QuantLib::Date& forwardDate, const QuantLib::Date& paymentDate, bool permanent);
		};

		class QleCashSettledEuropeanOptionLag : public Instrument {
			public:
				QleCashSettledEuropeanOptionLag(const QleProps& properties, QuantLib::Option::Type type, QuantLib::Real strike, const QuantLib::Date& expiryDate,
						QuantLib::Natural paymentLag, const QuantLib::Calendar& paymentCalendar, QuantLib::BusinessDayConvention paymentConvention, bool automaticExercise, bool exercised, QuantLib::Real priceAtExercise, bool permanent);
		};

		class QleCashSettledEuropeanOptionDigital : public Instrument {
			public:
				QleCashSettledEuropeanOptionDigital(const QleProps& properties, QuantLib::Option::Type type, QuantLib::Real strike, QuantLib::Real cashPayoff,
						const QuantLib::Date& expiryDate, const QuantLib::Date& paymentDate, bool automaticExercise, bool exercised, QuantLib::Real priceAtExercise, bool permanent);
		};

		class QleCashSettledEuropeanOption : public Instrument {
			public:
				QleCashSettledEuropeanOption(const QleProps& properties, QuantLib::Option::Type type, QuantLib::Real strike,
																		 const QuantLib::Date& expiryDate, const QuantLib::Date& paymentDate,
																		 bool automaticExercise, bool exercised, QuantLib::Real priceAtExercise,
																		 bool permanent);
		};

		// swaps

		class QleTenorBasisSwap : public Swap {
			public:
				QleTenorBasisSwap(const QleProps& properties, QuantLib::Real nominal, const QleSchedulePtr& paySchedule,
													const QleIborPtr& payIndex, QuantLib::Spread paySpread, const QleSchedulePtr& recSchedule,
													const QleIborPtr& recIndex, QuantLib::Spread recSpread, bool includeSpread,
													bool spreadOnRec, QuantExt::SubPeriodsCoupon1::Type type, bool payIsAveraged,
													bool recIsAveraged, bool permanent);
		};

		class QleTenorBasisSwapTenor : public Swap {
			public:
				QleTenorBasisSwapTenor(const QleProps& properties, const QuantLib::Date& effectiveDate, QuantLib::Real nominal,
						const QuantLib::Period& swapTenor, const QleIborPtr& payIndex, QuantLib::Spread paySpread,
						const QuantLib::Period& payFrequency, const QleIborPtr& recIndex, QuantLib::Spread recSpread,
						const QuantLib::Period& recFrequency, QuantLib::DateGeneration::Rule rule, bool includeSpread,
						bool spreadOnRec, QuantExt::SubPeriodsCoupon1::Type type, bool payIsAveraged, bool recIsAveraged,
						bool permanent);
		};

		class QleSubPeriodsSwap : public Swap {
			public:
				QleSubPeriodsSwap(const QleProps& properties, const QuantLib::Date& effectiveDate, QuantLib::Real nominal,
													const QuantLib::Period& swapTenor, bool isPayer, const QuantLib::Period& fixedTenor,
													QuantLib::Rate fixedRate, const QuantLib::Calendar& fixedCalendar,
													const QuantLib::DayCounter& fixedDayCount, QuantLib::BusinessDayConvention fixedConvention,
													const QuantLib::Period& floatPayTenor, const QleIborPtr& iborIndex,
													const QuantLib::DayCounter& floatingDayCount, QuantLib::DateGeneration::Rule rule,
													QuantExt::SubPeriodsCoupon1::Type type, bool permanent);
		};

		class QleCrossCcySwap : public Swap {
			public:
				QleCrossCcySwap(const QleProps& properties, const std::vector<boost::shared_ptr<Leg> >& legs,
												const std::vector<bool>& payer, const std::vector<QuantLib::Currency>& currencies,
												bool permanent);
		};

		class QleCrossCcyBasisSwap : public Swap {
			public:
				QleCrossCcyBasisSwap(const QleProps& properties, QuantLib::Real payNominal,
														 const QuantLib::Currency& payCurrency, const QleSchedulePtr& paySchedule,
														 const QleIborPtr& payIndex, QuantLib::Spread paySpread, QuantLib::Real payGearing,
														 QuantLib::Real recNominal, const QuantLib::Currency& recCurrency,
														 const QleSchedulePtr& recSchedule, const QleIborPtr& recIndex,
														 QuantLib::Spread recSpread, QuantLib::Real recGearing, bool permanent);
		};

		class QleCrossCcyFixFloatSwap : public Swap {
			public:
				QleCrossCcyFixFloatSwap(const QleProps& properties, bool payFixed, QuantLib::Real fixedNominal,
																const QuantLib::Currency& fixedCurrency, const QleSchedulePtr& fixedSchedule,
																QuantLib::Rate fixedRate, const QuantLib::DayCounter& fixedDayCount,
																QuantLib::BusinessDayConvention fixedPaymentBdc, QuantLib::Natural fixedPaymentLag,
																const QuantLib::Calendar& fixedPaymentCalendar, QuantLib::Real floatNominal,
																const QuantLib::Currency& floatCurrency, const QleSchedulePtr& floatSchedule,
																const QleIborPtr& floatIndex, QuantLib::Spread floatSpread,
																QuantLib::BusinessDayConvention floatPaymentBdc, QuantLib::Natural floatPaymentLag,
																const QuantLib::Calendar& floatPaymentCalendar, bool permanent);
		};

		class QleCrossCcyBasisMtMResetSwap : public Swap {
			public:
				QleCrossCcyBasisMtMResetSwap(const QleProps& properties, QuantLib::Real foreignNominal,
																		 const QuantLib::Currency& foreignCurrency,
																		 const QleSchedulePtr& foreignSchedule, const QleIborPtr& foreignIndex,
																		 QuantLib::Spread foreignSpread, const QuantLib::Currency& domesticCurrency,
																		 const QleSchedulePtr& domesticSchedule, const QleIborPtr& domesticIndex,
																		 QuantLib::Spread domesticSpread,
																		 const boost::shared_ptr<QuantExt::FxIndex>& fxIndex, bool receiveDomestic,
																		 bool permanent);
		};

		class QleCrossCcyFixFloatMtMResetSwap : public Swap {
			public:
				QleCrossCcyFixFloatMtMResetSwap(const QleProps& properties, QuantLib::Real nominal,
																				const QuantLib::Currency& fixedCurrency,
																				const QleSchedulePtr& fixedSchedule, QuantLib::Rate fixedRate,
																				const QuantLib::DayCounter& fixedDayCount,
																				QuantLib::BusinessDayConvention fixedPaymentBdc,
																				QuantLib::Natural fixedPaymentLag,
																				const QuantLib::Calendar& fixedPaymentCalendar,
																				const QuantLib::Currency& floatCurrency,
																				const QleSchedulePtr& floatSchedule, const QleIborPtr& floatIndex,
																				QuantLib::Spread floatSpread, QuantLib::BusinessDayConvention floatPaymentBdc,
																				QuantLib::Natural floatPaymentLag,
																				const QuantLib::Calendar& floatPaymentCalendar,
																				const boost::shared_ptr<QuantExt::FxIndex>& fxIndex, bool resetsOnFloatLeg,
																				bool receiveFixed, bool permanent);
		};

		class QleVanillaCrossCurrencySwap : public Swap {
			public:
				QleVanillaCrossCurrencySwap(const QleProps& properties, bool payFixed, const QuantLib::Currency& fixedCcy, QuantLib::Real fixedNominal,
						const QleSchedulePtr& fixedSchedule, QuantLib::Rate fixedRate, const QuantLib::DayCounter& fixedDayCount,
						const QuantLib::Currency& floatCcy, QuantLib::Real floatNominal, const QleSchedulePtr& floatSchedule,
						const QleIborPtr& iborIndex, QuantLib::Rate floatSpread,
						bool isPhysicallySettled, bool isResettable, bool permanent);
		};

		class QleCrossCurrencySwapFixFloat : public Swap {
			public:
				QleCrossCurrencySwapFixFloat(const QleProps& properties, bool pay1, const QuantLib::Currency& ccy1, const std::vector<QuantLib::Real>& nominals1, const QleSchedulePtr& schedule1, const std::vector<QuantLib::Real>& fixedRates1, const QuantLib::DayCounter& dayCount1,
						const QuantLib::Currency& ccy2, const std::vector<QuantLib::Real>& nominals2, const QleSchedulePtr& schedule2, const QleIborPtr& index2, const std::vector<QuantLib::Real>& spreads2,
						bool isPhysicallySettled, bool isResettable, bool permanent);
		};

		class QleCrossCurrencySwapFixFix : public Swap {
			public:
				QleCrossCurrencySwapFixFix(const QleProps& properties, bool pay1, const QuantLib::Currency& ccy1, const std::vector<QuantLib::Real>& nominals1, const QleSchedulePtr& schedule1, const std::vector<QuantLib::Real>& fixedRates1, const QuantLib::DayCounter& dayCount1,
						const QuantLib::Currency& ccy2, const std::vector<QuantLib::Real>& nominals2, const QleSchedulePtr& schedule2, const std::vector<QuantLib::Real>& fixedRates2, const QuantLib::DayCounter& dayCount2,
						bool isPhysicallySettled, bool isResettable, bool permanent);
		};

		class QleCrossCurrencySwapFloatFloat : public Swap {
			public:
				QleCrossCurrencySwapFloatFloat(const QleProps& properties, bool pay1, const QuantLib::Currency& ccy1, const std::vector<QuantLib::Real>& nominals1, const QleSchedulePtr& schedule1, const QleIborPtr& index1, const std::vector<QuantLib::Real>& spreads1,
						const QuantLib::Currency& ccy2, const std::vector<QuantLib::Real>& nominals2, const QleSchedulePtr& schedule2, const QleIborPtr& index2, const std::vector<QuantLib::Real>& spreads2,
						bool isPhysicallySettled, bool isResettable, bool permanent);
		};

		class QleSwapOptimized : public Instrument {
			public:
				QleSwapOptimized(const QleProps& properties, const std::vector<boost::shared_ptr<Leg> >& legPtrs,
						const std::vector<bool>& payer, const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve, bool permanent);
		};

		class QleFxForwardOptimized : public Instrument {
			public:
				QleFxForwardOptimized(const QleProps& properties, QuantLib::Real nominal1, const QuantLib::Currency& currency1,
						QuantLib::Real nominal2, const QuantLib::Currency& currency2, const QuantLib::Date& maturityDate,
						bool payCurrency1, bool isPhysicallySettled, const QuantLib::Handle<QuantLib::YieldTermStructure>& curve1, const QuantLib::Handle<QuantLib::YieldTermStructure>& curve2,
						const QuantLib::Handle<QuantLib::Quote>& spotFx, bool permanent);
		};

		class QleAverageOIS : public Swap {
			public:
				QleAverageOIS(const QleProps& properties, bool payFixed, QuantLib::Real nominal,
											const QleSchedulePtr& fixedSchedule, QuantLib::Rate fixedRate,
											const QuantLib::DayCounter& fixedDayCounter, QuantLib::BusinessDayConvention fixedPaymentBdc,
											const QuantLib::Calendar& fixedPaymentCalendar, const QleSchedulePtr& onSchedule,
											const boost::shared_ptr<QuantLib::OvernightIndex>& overnightIndex,
											QuantLib::BusinessDayConvention onPaymentBdc, const QuantLib::Calendar& onPaymentCalendar,
											QuantLib::Natural rateCutoff, QuantLib::Spread onSpread, QuantLib::Real onGearing,
											bool permanent);
		};

		class QleFixedBMASwap : public Swap {
			public:
				QleFixedBMASwap(const QleProps& properties, bool payFixed, QuantLib::Real nominal,
												const QleSchedulePtr& fixedSchedule, QuantLib::Rate fixedRate,
												const QuantLib::DayCounter& fixedDayCount, const QleSchedulePtr& bmaSchedule,
												const boost::shared_ptr<QuantLib::Index>& bmaIndex, const QuantLib::DayCounter& bmaDayCount,
												bool permanent);
		};

		class QleBRLCdiSwap : public Swap {
			public:
				QleBRLCdiSwap(const QleProps& properties, bool payFixed, QuantLib::Real nominal,
											const QuantLib::Date& startDate, const QuantLib::Date& endDate, QuantLib::Rate fixedRate,
											const boost::shared_ptr<QuantLib::OvernightIndex>& overnightIndex, QuantLib::Spread spread,
											bool permanent);
		};

		// inspectors (no pricing engine required)

		std::vector<QuantLib::Date> qleDepositDates(const boost::shared_ptr<QuantLib::Instrument>& deposit);
		std::vector<QuantLib::Real> qleFxForwardNominals(const boost::shared_ptr<QuantLib::Instrument>& fxForward);
		std::vector<QuantLib::Real> qleCashPositionAmount(const boost::shared_ptr<QuantLib::Instrument>& cashPosition);
		std::vector<QuantLib::Real> qleForwardQuantityStrike(const boost::shared_ptr<QuantLib::Instrument>& forward);
		std::vector<QuantLib::Date> qleInstrumentMaturityDates(const std::vector<boost::shared_ptr<QuantLib::Instrument> >& instruments);
		std::vector<std::vector<ObjectHandler::property_t> > qleInstrumentAdditionalResults(
				const boost::shared_ptr<QuantLib::Instrument>& instrument);
		std::vector<std::vector<ObjectHandler::property_t> > qleInstrumentAdditionalResult(
				const boost::shared_ptr<QuantLib::Instrument>& instrument, const std::string& name);
}

#endif
