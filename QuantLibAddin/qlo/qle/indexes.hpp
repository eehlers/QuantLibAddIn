/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#ifndef qla_qle_indexes_hpp
#define qla_qle_indexes_hpp

#include <qle/termstructures/pricetermstructure.hpp>
#include <qlo/index.hpp>
#include <qlo/indexes/iborindex.hpp>
#include <qlo/indexes/interestrateindex.hpp>
#include <qlo/quote.hpp>
#include <ql/currency.hpp>
#include <ql/handle.hpp>
#include <ql/indexes/iborindex.hpp>
#include <ql/math/rounding.hpp>
#include <ql/quote.hpp>
#include <ql/termstructures/defaulttermstructure.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <ql/time/businessdayconvention.hpp>
#include <ql/time/calendar.hpp>
#include <ql/time/daycounter.hpp>
#include <ql/time/period.hpp>
#include <ql/termstructures/inflationtermstructure.hpp>
#include <string>
#include <vector>

namespace QuantLib {
		class Bond;
		class BMAIndex;
}

namespace QuantExt {
		class FxIndex;
		class EquityIndex2;
		class BondFuturesIndex;
}

namespace QuantLibAddin {

		class FxIndex : public Index {
			public:
				FxIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& familyName,
						QuantLib::Natural fixingDays,
						const QuantLib::Currency& source,
						const QuantLib::Currency& target,
						const QuantLib::Calendar& fixingCalendar,
						const QuantLib::Handle<QuantLib::Quote>& fxSpot,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& sourceYts,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& targetYts,
						bool fixingTriangulation,
						bool permanent);
			protected:
				OH_OBJ_CTOR(FxIndex, Index);
		};

		class GenericIborIndex : public IborIndex {
			public:
				GenericIborIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Period& tenor,
						const QuantLib::Currency& currency,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
						bool permanent);
		};

		class IborIndexWithFixingOverride : public IborIndex {
			public:
				IborIndexWithFixingOverride(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::IborIndex>& index,
						const std::vector<QuantLib::Date>& dates,
						const std::vector<double>& fixings,
						bool permanent);
		};

		class OvernightIndexWithFixingOverride : public OvernightIndex {
			public:
				OvernightIndexWithFixingOverride(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::OvernightIndex>& index, const std::vector<QuantLib::Date>& dates,
						const std::vector<double>& fixings, bool permanent);
		};

		class TermRateIndex : public IborIndex {
			public:
				TermRateIndex(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, const std::string& familyName,
						const QuantLib::Period& tenor, QuantLib::Natural settlementDays, const QuantLib::Currency& currency,
						const QuantLib::Calendar& fixingCalendar, QuantLib::BusinessDayConvention convention, bool endOfMonth,
						const QuantLib::DayCounter& dayCounter, const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
						const boost::shared_ptr<QuantLib::OvernightIndex>& rfrIndex, bool permanent);
		};

		class QleFxRateQuote : public Quote {
			public:
				QleFxRateQuote(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, const QuantLib::Handle<QuantLib::Quote>& spotQuote,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& sourceYts,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& targetYts, QuantLib::Natural fixingDays,
						const QuantLib::Calendar& fixingCalendar, bool permanent);
		};

		class QleFxSpotQuote : public Quote {
			public:
				QleFxSpotQuote(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, const QuantLib::Handle<QuantLib::Quote>& todaysQuote,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& sourceYts,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& targetYts, QuantLib::Natural fixingDays,
						const QuantLib::Calendar& fixingCalendar, bool permanent);
		};

		class FallbackIborIndex : public IborIndex {
			public:
				FallbackIborIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::IborIndex>& originalIndex,
						const boost::shared_ptr<QuantLib::OvernightIndex>& rfrIndex,
						QuantLib::Real spread,
						const QuantLib::Date& switchDate,
						bool useRfrCurve,
						bool permanent);
		};

		class FallbackIborIndexCurve : public IborIndex {
			public:
				FallbackIborIndexCurve(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::IborIndex>& originalIndex,
						const boost::shared_ptr<QuantLib::OvernightIndex>& rfrIndex, QuantLib::Real spread,
						const QuantLib::Date& switchDate, const QuantLib::Handle<QuantLib::YieldTermStructure>& forwardingCurve,
						bool permanent);
		};

		class FallbackOvernightIndex : public OvernightIndex {
			public:
				FallbackOvernightIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::OvernightIndex>& originalIndex,
						const boost::shared_ptr<QuantLib::OvernightIndex>& rfrIndex,
						QuantLib::Real spread,
						const QuantLib::Date& switchDate,
						bool useRfrCurve,
						bool permanent);
		};

		class FallbackOvernightIndexCurve : public OvernightIndex {
			public:
				FallbackOvernightIndexCurve(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::OvernightIndex>& originalIndex,
						const boost::shared_ptr<QuantLib::OvernightIndex>& rfrIndex, QuantLib::Real spread,
						const QuantLib::Date& switchDate, const QuantLib::Handle<QuantLib::YieldTermStructure>& forwardingCurve,
						bool permanent);
		};

		class InterpolatedIborIndex : public IborIndex {
			public:
				InterpolatedIborIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::IborIndex>& shortIndex,
						const boost::shared_ptr<QuantLib::IborIndex>& longIndex,
						QuantLib::Size calendarDays,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& overwriteEstimationCurve,
						bool parCouponMode,
						bool permanent);
		};

		class BMAIndexWrapper : public IborIndex {
			public:
				BMAIndexWrapper(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::Index>& bmaIndex,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
						bool permanent);
		};

		class QleYoYInflationIndexWrapper : public Index {
			public:
				QleYoYInflationIndexWrapper(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::Index>& zeroIndex,
						const QuantLib::Handle<QuantLib::YoYInflationTermStructure>& yoyCurve, bool permanent);
		};

		class GenericIndex : public Index {
			public:
				GenericIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& name,
						const QuantLib::Date& expiry,
						bool permanent);
		};

		class CompositeIndex : public Index {
			public:
				CompositeIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& name,
						const std::vector<boost::shared_ptr<QuantLib::Index> >& indexes,
						const std::vector<double>& weights,
						bool permanent);
		};

		class EquityIndex2 : public Index {
			public:
				EquityIndex2(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& familyName,
						const QuantLib::Calendar& fixingCalendar,
						const QuantLib::Currency& currency,
						const QuantLib::Handle<QuantLib::Quote>& spot,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& rateCurve,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& dividendCurve,
						bool permanent);
			protected:
				OH_OBJ_CTOR(EquityIndex2, Index);
		};

		class CompoEquityIndex : public EquityIndex2 {
			public:
				CompoEquityIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantExt::EquityIndex2>& source,
						const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
						const QuantLib::Date& dividendCutoffDate,
						bool permanent);
		};

		std::string equityIndexAddDividend(
				const boost::shared_ptr<QuantExt::EquityIndex2>& index,
				const QuantLib::Date& exDate,
				QuantLib::Real rate,
				const QuantLib::Date& payDate,
				const QuantLib::Date& announcementDate,
				bool forceOverwrite);

		QuantLib::Real equityIndexDividendsBetweenDates(
				const boost::shared_ptr<QuantExt::EquityIndex2>& index,
				const QuantLib::Date& startDate,
				const QuantLib::Date& endDate);

		class BondIndex : public Index {
			public:
				BondIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& securityName,
						bool dirty,
						bool relative,
						const QuantLib::Calendar& fixingCalendar,
						const boost::shared_ptr<QuantLib::Bond>& bond,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve,
						const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& defaultCurve,
						const QuantLib::Handle<QuantLib::Quote>& recoveryRate,
						const QuantLib::Handle<QuantLib::Quote>& securitySpread,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& incomeCurve,
						bool conditionalOnSurvival,
						const QuantLib::Date& issueDate,
						bool permanent);
		};

		class BondFuturesIndex : public Index {
			public:
				BondFuturesIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& futureContract,
						const QuantLib::Date& expiryDate,
						const boost::shared_ptr<QuantLib::Bond>& ctd,
						QuantLib::Real conversionFactor,
						bool dirty,
						bool permanent);
		};

		class BondFutureQuote : public Quote {
			public:
				BondFutureQuote(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantExt::BondFuturesIndex>& index,
						bool permanent);
		};

		class ConstantMaturityBondIndex : public InterestRateIndex {
			public:
				ConstantMaturityBondIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& familyName,
						const QuantLib::Period& tenor,
						QuantLib::Natural settlementDays,
						const QuantLib::Currency& currency,
						const QuantLib::Calendar& fixingCalendar,
						const QuantLib::DayCounter& dayCounter,
						QuantLib::BusinessDayConvention convention,
						bool endOfMonth,
						const boost::shared_ptr<QuantLib::Bond>& bond,
						bool permanent);
		};

		class QleBEHICP : public Index {
			public:
				QleBEHICP(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent);
		};

		class QleCACPI : public Index {
			public:
				QleCACPI(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent);
		};

		class QleDECPI : public Index {
			public:
				QleDECPI(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent);
		};

		class QleDKCPI : public Index {
			public:
				QleDKCPI(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent);
		};

		class QleESCPI : public Index {
			public:
				QleESCPI(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent);
		};

		class QleFRCPI : public Index {
			public:
				QleFRCPI(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent);
		};

		class QleSECPI : public Index {
			public:
				QleSECPI(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent);
		};

		class CommoditySpotIndex : public Index {
			public:
				CommoditySpotIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& underlyingName,
						const QuantLib::Calendar& fixingCalendar,
						bool permanent);
		};

		class CommodityFuturesIndex : public Index {
			public:
				CommodityFuturesIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& underlyingName,
						const QuantLib::Date& expiryDate,
						const QuantLib::Calendar& fixingCalendar,
						bool keepDays,
						bool permanent);
		};

		class OffPeakPowerIndex : public Index {
			public:
				OffPeakPowerIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& underlyingName,
						const QuantLib::Date& expiryDate,
						const boost::shared_ptr<QuantLib::Index>& offPeakIndex,
						const boost::shared_ptr<QuantLib::Index>& peakIndex,
						QuantLib::Real offPeakHours,
						const QuantLib::Calendar& peakCalendar,
						const QuantLib::Handle<QuantExt::PriceTermStructure>& priceCurve,
						bool permanent);
		};

}

#endif
