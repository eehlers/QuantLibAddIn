/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#ifndef qla_qle_cashflows_hpp
#define qla_qle_cashflows_hpp

#include <ql/termstructures/volatility/inflation/yoyinflationoptionletvolatilitystructure.hpp>
#include <qlo/leg.hpp>
#include <qlo/baseinstruments.hpp>
#include <qlo/couponvectors.hpp>
#include <ql/time/date.hpp>
#include <ql/time/daycounter.hpp>
#include <ql/time/calendar.hpp>
#include <ql/time/businessdayconvention.hpp>
#include <ql/compounding.hpp>
#include <ql/handle.hpp>
#include <ql/time/calendar.hpp>
#include <ql/instrument.hpp>
#include <ql/cashflows/duration.hpp>
#include <ql/instruments/creditdefaultswap.hpp>
#include <ql/currency.hpp>
#include <ql/indexes/inflationindex.hpp>
#include <ql/instruments/bond.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <ql/termstructures/defaulttermstructure.hpp>
#include <ql/termstructures/inflationtermstructure.hpp>
#include <ql/termstructures/volatility/inflation/cpivolatilitystructure.hpp>
#include <vector>
#include <string>
#include <qle/cashflows/typedcashflow.hpp>
#include <ql/cashflows/inflationcouponpricer.hpp>
#include <ql/instruments/inflationcapfloor.hpp>
#include <qle/cashflows/averageonindexedcouponpricer.hpp>
#include <qle/cashflows/interpolatediborcouponpricer.hpp>
#include <qle/cashflows/subperiodscoupon.hpp>

namespace QuantLib {
		class Schedule;
		class Index;
		class IborIndex;
		class OvernightIndex;
		class SwapIndex;
		class Quote;
		class YieldTermStructure;
		class OptionletVolatilityStructure;
		class SwaptionVolatilityStructure;
		class BlackVolTermStructure;
}

namespace QuantExt {
		class FxIndex;
		class EquityIndex2;
		class ConstantMaturityBondIndex;
		class InterpolatedIborIndex;
}

namespace QuantLibAddin {

		class FXLinkedCashFlowLeg : public Leg {
			public:
				FXLinkedCashFlowLeg(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::vector<QuantLib::Date>& cashFlowDates,
						const std::vector<QuantLib::Date>& fixingDates,
						const std::vector<QuantLib::Real>& foreignAmounts,
						const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
						bool permanent);
		};

		class QleFloatingAnnuityLeg : public Leg {
			public:
				QleFloatingAnnuityLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::Schedule>& schedule, const boost::shared_ptr<QuantLib::IborIndex>& index,
						QuantLib::Real nominal, QuantLib::Real annuity, const QuantLib::DayCounter& dayCounter,
						QuantLib::BusinessDayConvention paymentConvention, QuantLib::Spread spread, bool underflow, bool permanent);
		};

		class QleAverageFXLinkedCashFlowLeg : public Leg {
			public:
				QleAverageFXLinkedCashFlowLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Date& cashFlowDate, const std::vector<QuantLib::Date>& fixingDates,
						QuantLib::Real foreignAmount, const boost::shared_ptr<QuantExt::FxIndex>& fxIndex, bool inverted,
						bool permanent);
		};

		class FloatingRateFXLinkedNotionalLeg : public Leg {
			public:
				FloatingRateFXLinkedNotionalLeg(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Leg& underlying,
						const std::vector<QuantLib::Date>& fxFixingDates,
						QuantLib::Real foreignAmount,
						const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
						bool permanent);
		};

		// legs

		class QleOvernightLeg : public Leg {
			public:
				QleOvernightLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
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
												bool permanent);
		};

		class QleAverageONLeg : public Leg {
			public:
				QleAverageONLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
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
												bool permanent);
		};

		class QleSubPeriodsLeg : public Leg {
			public:
				QleSubPeriodsLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
												 const boost::shared_ptr<QuantLib::Schedule>& schedule,
												 const boost::shared_ptr<QuantLib::IborIndex>& index,
												 const std::vector<QuantLib::Real>& nominals,
												 const QuantLib::DayCounter& paymentDayCounter,
												 QuantLib::BusinessDayConvention paymentConvention,
												 QuantExt::SubPeriodsCoupon1::Type type,
												 const std::vector<QuantLib::Real>& gearings,
												 const std::vector<QuantLib::Real>& spreads,
												 const QuantLib::Calendar& paymentCalendar,
												 QuantLib::Natural paymentLag,
												 bool permanent);
		};

		class QleCmbLeg : public Leg {
			public:
				QleCmbLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
									const boost::shared_ptr<QuantLib::Schedule>& schedule,
									const std::vector<boost::shared_ptr<QuantLib::Index> >& bondIndexes,
									const std::vector<QuantLib::Real>& nominals,
									const QuantLib::DayCounter& paymentDayCounter,
									QuantLib::BusinessDayConvention paymentConvention,
									const std::vector<QuantLib::Natural>& fixingDays,
									const std::vector<QuantLib::Real>& gearings,
									const std::vector<QuantLib::Real>& spreads,
									bool permanent);
		};

		class QleDurationAdjustedCmsLeg : public Leg {
			public:
				QleDurationAdjustedCmsLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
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
																	bool permanent);
		};

		class QleEquityLeg : public Leg {
			public:
				QleEquityLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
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
										 bool permanent);
		};

		class QleEquityMarginLeg : public Leg {
			public:
				QleEquityMarginLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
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
													 bool permanent);
		};

		class QleTRSLeg : public Leg {
			public:
				QleTRSLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
									const std::vector<QuantLib::Date>& valuationDates,
									const std::vector<QuantLib::Date>& paymentDates,
									QuantLib::Real notional,
									const boost::shared_ptr<QuantLib::Index>& index,
									const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
									QuantLib::Real initialPrice,
									bool bond,
									bool permanent);
		};

		class QleIndexedCouponLeg : public Leg {
			public:
				QleIndexedCouponLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
														const QuantLib::Leg& underlying,
														QuantLib::Real quantity,
														const boost::shared_ptr<QuantLib::Index>& index,
														QuantLib::Real initialFixing,
														QuantLib::Size fixingDays,
														const QuantLib::Calendar& fixingCalendar,
														QuantLib::BusinessDayConvention fixingConvention,
														bool permanent);
		};

		class QleScaledLeg : public Leg {
			public:
				QleScaledLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
										 const QuantLib::Leg& underlying,
										 QuantLib::Real multiplier,
										 bool permanent);
		};

		class QleTypedCashFlowLeg : public Leg {
			public:
				QleTypedCashFlowLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
														const std::vector<QuantLib::Real>& amounts,
														const std::vector<QuantLib::Date>& dates,
														QuantExt::TypedCashFlow::Type type,
														bool permanent);
		};

		class QleZeroFixedCouponLeg : public Leg {
			public:
				QleZeroFixedCouponLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
															const QuantLib::Date& paymentDate,
															QuantLib::Real notional,
															QuantLib::Real rate,
															const QuantLib::DayCounter& dayCounter,
															const std::vector<QuantLib::Date>& dates,
															QuantLib::Compounding compounding,
															bool subtractNotional,
															bool permanent);
		};

		class QleIborFraCouponLeg : public Leg {
			public:
				QleIborFraCouponLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
														const QuantLib::Date& startDate,
														const QuantLib::Date& endDate,
														QuantLib::Real nominal,
														const boost::shared_ptr<QuantLib::IborIndex>& index,
														QuantLib::Real strikeRate,
														bool permanent);
		};

		class QleCPILeg : public Leg {
			public:
				QleCPILeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
								const boost::shared_ptr<QuantLib::Schedule>& schedule,
								const boost::shared_ptr<QuantLib::Index>& index,
								const QuantLib::Handle<QuantLib::YieldTermStructure>& rateCurve,
								QuantLib::Real baseCPI,
								const QuantLib::Period& observationLag,
								QuantLib::Real notional,
								QuantLib::Real fixedRate,
								const QuantLib::DayCounter& paymentDayCounter,
								QuantLib::CPI::InterpolationType interpolation,
								bool subtractInflationNominal,
								QuantLib::Real cap,
								QuantLib::Real floor,
								const QuantLib::Handle<QuantLib::CPIVolatilitySurface>& vol,
								bool bachelier,
								bool permanent);
		};

		class QleYoYInflationLeg : public Leg {
			public:
				QleYoYInflationLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::Schedule>& schedule, const QuantLib::Calendar& paymentCalendar,
						const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Period& observationLag,
						QuantLib::CPI::InterpolationType interpolation, const std::vector<QuantLib::Real>& notionals,
						const QuantLib::DayCounter& paymentDayCounter, QuantLib::BusinessDayConvention paymentAdjustment,
						QuantLib::Natural fixingDays, QuantLib::Real gearing, QuantLib::Real spread,
						QuantLib::Real cap, QuantLib::Real floor, const QuantLib::Handle<QuantLib::YieldTermStructure>& rateCurve,
						bool addInflationNotional,
						const boost::shared_ptr<QuantLib::YoYInflationCouponPricer>& pricer, bool permanent);
		};

		class YoYInflationCouponPricer : public ObjectHandler::LibraryObject<QuantLib::YoYInflationCouponPricer> {
			protected:
				YoYInflationCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent)
				: ObjectHandler::LibraryObject<QuantLib::YoYInflationCouponPricer>(properties, permanent) {}
		};

		class QleBlackYoYInflationCouponPricer : public YoYInflationCouponPricer {
			public:
				QleBlackYoYInflationCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YoYOptionletVolatilitySurface>& vol,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& rateCurve, bool permanent);
		};

		class QleUnitDisplacedBlackYoYInflationCouponPricer : public YoYInflationCouponPricer {
			public:
				QleUnitDisplacedBlackYoYInflationCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YoYOptionletVolatilitySurface>& vol,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& rateCurve, bool permanent);
		};

		class QleBachelierYoYInflationCouponPricer : public YoYInflationCouponPricer {
			public:
				QleBachelierYoYInflationCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Handle<QuantLib::YoYOptionletVolatilitySurface>& vol,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& rateCurve, bool permanent);
		};

		class QleYoYInflationCapFloor : public Instrument {
			public:
				QleYoYInflationCapFloor(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						QuantLib::YoYInflationCapFloor::Type capFloorType, const QuantLib::Leg& yoyLeg,
						const std::vector<QuantLib::Rate>& capRates, const std::vector<QuantLib::Rate>& floorRates, bool permanent);
		};

		class QleInterpolatedIborLeg : public Leg {
			public:
				QleInterpolatedIborLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
															 const boost::shared_ptr<QuantLib::Schedule>& schedule,
															 const boost::shared_ptr<QuantExt::InterpolatedIborIndex>& index,
															 QuantLib::Real nominal,
															 const QuantLib::DayCounter& paymentDayCounter,
															 QuantLib::BusinessDayConvention paymentConvention,
															 QuantLib::Natural fixingDays,
															 QuantLib::Real gearing,
															 QuantLib::Real spread,
															 bool inArrears,
															 bool permanent);
		};

		class QleFixedRateFXLinkedNotionalLeg : public Leg {
			public:
				QleFixedRateFXLinkedNotionalLeg(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																				const QuantLib::Leg& underlying,
																				const std::vector<QuantLib::Date>& fxFixingDates,
																				QuantLib::Real foreignAmount,
																				const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
																				bool permanent);
		};

		// coupon pricers

		class QleOvernightIndexedCouponPricer : public FloatingRateCouponPricer {
			public:
				QleOvernightIndexedCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent);
		};

		class QleAverageONIndexedCouponPricer : public FloatingRateCouponPricer {
			public:
				QleAverageONIndexedCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																				QuantExt::AverageONIndexedCouponPricer::Approximation approximation, bool permanent);
		};

		class QleBlackOvernightIndexedCouponPricer : public FloatingRateCouponPricer {
			public:
				QleBlackOvernightIndexedCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																						 const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& vol,
																						 bool permanent);
		};

		class QleBlackAverageONIndexedCouponPricer : public FloatingRateCouponPricer {
			public:
				QleBlackAverageONIndexedCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																						 const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& vol,
																						 bool permanent);
		};

		class QleBlackAverageBMACouponPricer : public FloatingRateCouponPricer {
			public:
				QleBlackAverageBMACouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																			 const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& vol,
																			 bool permanent);
		};

		class QleSubPeriodsCouponPricer : public FloatingRateCouponPricer {
			public:
				QleSubPeriodsCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent);
		};

		class QleBRLCdiCouponPricer : public FloatingRateCouponPricer {
			public:
				QleBRLCdiCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent);
		};

		class QleCmbCouponPricer : public FloatingRateCouponPricer {
			public:
				QleCmbCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent);
		};

		class QleBlackInterpolatedIborCouponPricer : public FloatingRateCouponPricer {
			public:
				QleBlackInterpolatedIborCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																						 const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& vol,
																						 QuantExt::BlackInterpolatedIborCouponPricer::TimingAdjustment timingAdjustment,
																						 const QuantLib::Handle<QuantLib::Quote>& correlation,
																						 bool permanent);
		};

		class QleBlackIborQuantoCouponPricer : public FloatingRateCouponPricer {
			public:
				QleBlackIborQuantoCouponPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																			 const QuantLib::Handle<QuantLib::BlackVolTermStructure>& fxVol,
																			 const QuantLib::Handle<QuantLib::Quote>& correlation,
																			 const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& capletVol,
																			 bool permanent);
		};

		class QleRangeAccrualPricerByCallSpread : public FloatingRateCouponPricer {
			public:
				QleRangeAccrualPricerByCallSpread(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																					const QuantLib::Handle<QuantLib::OptionletVolatilityStructure>& vol,
																					QuantLib::Real eps, bool permanent);
		};

		class QleDurationAdjustedCmsCouponTsrPricer : public FloatingRateCouponPricer {
			public:
				QleDurationAdjustedCmsCouponTsrPricer(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
																							const QuantLib::Handle<QuantLib::SwaptionVolatilityStructure>& vol,
																							const QuantLib::Handle<QuantLib::Quote>& meanReversion,
																							QuantLib::Real lowerBound,
																							QuantLib::Real upperBound,
																							bool permanent);
		};

		// QuantExt::CashFlows utilities

		std::vector<QuantLib::Real> qleFairRate(const std::vector<boost::shared_ptr<Leg> >& legs, const std::vector<bool>& payer,
				const std::vector<QuantLib::Handle<QuantLib::YieldTermStructure>>& discountCurves, const std::vector<QuantLib::Real>& fxSpotToBase);
		std::vector<QuantLib::Real> qleFairRateFromNpvBps(QuantLib::Real fixedBps, QuantLib::Real floatingNpv, QuantLib::Real floatingSpreadNpv);
		QuantLib::Real qleGetOisAtmLevel(const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Date& fixingDate, const QuantLib::Period& period);
		QuantLib::Real qleGetIndexRate(const QuantLib::Date& fixingDate, const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Period& period);
		std::vector<QuantLib::Real> qleGetCreditCurveTimes(const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& curve);
		QuantLib::Real qleInflationTime(const QuantLib::Date& date, const QuantLib::Handle<QuantLib::ZeroInflationTermStructure>& curve,
				bool indexIsInterpolated, const QuantLib::DayCounter& dayCounter);
		QuantLib::Real qleZeroInflationCpiFixing(const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Date& maturity,
				const QuantLib::Period& obsLag, bool interpolated);
		QuantLib::Date qleZeroInflationFixingDate(const QuantLib::Date& date, const QuantLib::Period& obsLag, QuantLib::Frequency frequency, bool interpolated);
		QuantLib::Date qleZeroInflationLastAvailableFixing(const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Date& asof,
				const QuantLib::Period& obsLag);
		bool qleZeroInflationIsCPIVolSurfaceLogNormal(const QuantLib::Handle<QuantLib::CPIVolatilitySurface>& surface);
		QuantLib::Real qleInflationLinkedBondQuoteFactor(const boost::shared_ptr<QuantLib::Bond>& bond);
		QuantLib::Date qleDetermineLatestRelevantDate(const std::vector<boost::shared_ptr<Leg> >& legs, const std::vector<bool>& includeIndexEstimationEndDate);

		bool qleIsMetal(const QuantLib::Currency& currency);

		std::vector<QuantLib::Real> qleBondForwardPrice(const boost::shared_ptr<QuantLib::Instrument>& instrument, const QuantLib::Date& forwardDate,
				const QuantLib::Date& settlementDate, bool conditionalOnSurvival);
		QuantLib::Real qleBondForwardYield(const boost::shared_ptr<QuantLib::Instrument>& instrument, QuantLib::Real price, const QuantLib::DayCounter& dayCounter,
				QuantLib::Compounding compounding, QuantLib::Frequency frequency, const QuantLib::Date& forwardDate, const QuantLib::Date& settlementDate);
		QuantLib::Real qleBondForwardDuration(const boost::shared_ptr<QuantLib::Instrument>& instrument, QuantLib::Real yield, const QuantLib::DayCounter& dayCounter,
				QuantLib::Compounding compounding, QuantLib::Frequency frequency, QuantLib::Duration::Type type, const QuantLib::Date& forwardDate,
				const QuantLib::Date& settlementDate);
		QuantLib::Real qleForwardRiskyAnnuityStrike(const QuantLib::Handle<QuantLib::YieldTermStructure>& discount, QuantLib::Real strike,
				const QuantLib::Date& exerciseDate, QuantLib::Real recovery, const boost::shared_ptr<QuantLib::CreditDefaultSwap>& swap);

		std::vector<QuantLib::Date> qleCommodityPricingDates(const QuantLib::Date& start, const QuantLib::Date& end, const QuantLib::Calendar& pricingCalendar,
				bool excludeStart, bool includeEnd, bool useBusinessDays);
		bool qleCommodityIsPricingDate(const QuantLib::Date& d, const QuantLib::Calendar& pricingCalendar, bool useBusinessDays);
		QuantLib::Real qleRoundWithPrecision(QuantLib::Real value, QuantLib::Natural precision, QuantLib::Natural preRoundPrecision);

		QuantLib::Real cashFlowsSumCashflows(const QuantLib::Leg& leg, const QuantLib::Date& startDate, const QuantLib::Date& endDate);
		std::vector<QuantLib::Real> cashFlowsCouponRates(const QuantLib::Leg& leg);
		std::vector<QuantLib::Real> cashFlowsCouponDcfRates(const QuantLib::Leg& leg);
		QuantLib::Real cashFlowsSpreadNpv(const QuantLib::Leg& leg,
																			const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve,
																			bool includeSettlementDateFlows,
																			const QuantLib::Date& settlementDate,
																			const QuantLib::Date& npvDate);

}

#endif
