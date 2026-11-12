/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#if defined(HAVE_CONFIG_H)
		#include <qlo/config.hpp>
#endif

#include <qlo/qle/indexes.hpp>

#include <ql/indexes/bmaindex.hpp>
#include <ql/instruments/bond.hpp>
#include <qle/indexes/behicp.hpp>
#include <qle/indexes/bmaindexwrapper.hpp>
#include <qle/indexes/bondindex.hpp>
#include <qle/indexes/bondfuturesindex.hpp>
#include <qle/indexes/cacpi.hpp>
#include <qle/indexes/commodityindex.hpp>
#include <qle/indexes/compoequityindex.hpp>
#include <qle/indexes/compositeindex.hpp>
#include <qle/indexes/decpi.hpp>
#include <qle/indexes/dkcpi.hpp>
#include <qle/indexes/equityindex.hpp>
#include <qle/indexes/escpi.hpp>
#include <qle/indexes/fallbackiborindex.hpp>
#include <qle/indexes/fallbackovernightindex.hpp>
#include <qle/indexes/frcpi.hpp>
#include <qle/indexes/fxindex.hpp>
#include <qle/indexes/inflationindexwrapper.hpp>
#include <ql/indexes/inflationindex.hpp>
#include <qle/indexes/ibor/termrateindex.hpp>
#include <qle/indexes/genericiborindex.hpp>
#include <qle/indexes/genericindex.hpp>
#include <qle/indexes/iborindexfixingoverride.hpp>
#include <qle/indexes/interpolatediborindex.hpp>
#include <qle/indexes/offpeakpowerindex.hpp>
#include <qle/indexes/secpi.hpp>
#include <qle/quotes/bondfuturequote.hpp>

#include <oh/exception.hpp>
#include <map>

namespace QuantLibAddin {

		FxIndex::FxIndex(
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
						bool permanent)
		: Index(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::FxIndex(
								familyName,
								fixingDays,
								source,
								target,
								fixingCalendar,
								fxSpot,
								sourceYts,
								targetYts,
								fixingTriangulation));
		}

		GenericIborIndex::GenericIborIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Period& tenor,
						const QuantLib::Currency& currency,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
						bool permanent)
		: IborIndex(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::GenericIborIndex(tenor, currency, h));
		}

		IborIndexWithFixingOverride::IborIndexWithFixingOverride(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::IborIndex>& index,
						const std::vector<QuantLib::Date>& dates,
						const std::vector<double>& fixings,
						bool permanent)
		: IborIndex(properties, permanent)
		{
				OH_REQUIRE(dates.size() == fixings.size(),
						"number of override dates (" << dates.size() << ") does not match number of fixings ("
						<< fixings.size() << ")");
				std::map<QuantLib::Date, double> overrides;
				for (QuantLib::Size i = 0; i < dates.size(); ++i)
						overrides[dates[i]] = fixings[i];
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::IborIndexWithFixingOverride(index, overrides));
		}

		OvernightIndexWithFixingOverride::OvernightIndexWithFixingOverride(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::OvernightIndex>& index, const std::vector<QuantLib::Date>& dates,
						const std::vector<double>& fixings, bool permanent)
		: OvernightIndex(properties, permanent)
		{
				OH_REQUIRE(dates.size() == fixings.size(),
						"number of override dates (" << dates.size() << ") does not match number of fixings ("
						<< fixings.size() << ")");
				std::map<QuantLib::Date, double> overrides;
				for (QuantLib::Size i = 0; i < dates.size(); ++i)
						overrides[dates[i]] = fixings[i];
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::OvernightIndexWithFixingOverride(index, overrides));
		}

		TermRateIndex::TermRateIndex(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, const std::string& familyName,
						const QuantLib::Period& tenor, QuantLib::Natural settlementDays, const QuantLib::Currency& currency,
						const QuantLib::Calendar& fixingCalendar, QuantLib::BusinessDayConvention convention, bool endOfMonth,
						const QuantLib::DayCounter& dayCounter, const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
						const boost::shared_ptr<QuantLib::OvernightIndex>& rfrIndex, bool permanent)
		: IborIndex(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(new QuantExt::TermRateIndex(familyName, tenor,
						settlementDays, currency, fixingCalendar, convention, endOfMonth, dayCounter, h, rfrIndex));
		}

		QleFxRateQuote::QleFxRateQuote(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, const QuantLib::Handle<QuantLib::Quote>& spotQuote,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& sourceYts,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& targetYts, QuantLib::Natural fixingDays,
						const QuantLib::Calendar& fixingCalendar, bool permanent)
		: Quote(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Quote>(
						new QuantExt::FxRateQuote(spotQuote, sourceYts, targetYts, fixingDays, fixingCalendar));
		}

		QleFxSpotQuote::QleFxSpotQuote(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, const QuantLib::Handle<QuantLib::Quote>& todaysQuote,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& sourceYts,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& targetYts, QuantLib::Natural fixingDays,
						const QuantLib::Calendar& fixingCalendar, bool permanent)
		: Quote(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Quote>(
						new QuantExt::FxSpotQuote(todaysQuote, sourceYts, targetYts, fixingDays, fixingCalendar));
		}

		FallbackIborIndex::FallbackIborIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::IborIndex>& originalIndex,
						const boost::shared_ptr<QuantLib::OvernightIndex>& rfrIndex,
						QuantLib::Real spread,
						const QuantLib::Date& switchDate,
						bool useRfrCurve,
						bool permanent)
		: IborIndex(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::FallbackIborIndex(originalIndex, rfrIndex, spread, switchDate, useRfrCurve));
		}

		FallbackIborIndexCurve::FallbackIborIndexCurve(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::IborIndex>& originalIndex,
						const boost::shared_ptr<QuantLib::OvernightIndex>& rfrIndex, QuantLib::Real spread,
						const QuantLib::Date& switchDate, const QuantLib::Handle<QuantLib::YieldTermStructure>& forwardingCurve,
						bool permanent)
		: IborIndex(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::FallbackIborIndex(originalIndex, rfrIndex, spread, switchDate, forwardingCurve));
		}

		FallbackOvernightIndex::FallbackOvernightIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::OvernightIndex>& originalIndex,
						const boost::shared_ptr<QuantLib::OvernightIndex>& rfrIndex,
						QuantLib::Real spread,
						const QuantLib::Date& switchDate,
						bool useRfrCurve,
						bool permanent)
		: OvernightIndex(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::FallbackOvernightIndex(originalIndex, rfrIndex, spread, switchDate, useRfrCurve));
		}

		FallbackOvernightIndexCurve::FallbackOvernightIndexCurve(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::OvernightIndex>& originalIndex,
						const boost::shared_ptr<QuantLib::OvernightIndex>& rfrIndex, QuantLib::Real spread,
						const QuantLib::Date& switchDate, const QuantLib::Handle<QuantLib::YieldTermStructure>& forwardingCurve,
						bool permanent)
		: OvernightIndex(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::FallbackOvernightIndex(originalIndex, rfrIndex, spread, switchDate, forwardingCurve));
		}

		InterpolatedIborIndex::InterpolatedIborIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::IborIndex>& shortIndex,
						const boost::shared_ptr<QuantLib::IborIndex>& longIndex,
						QuantLib::Size calendarDays,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& overwriteEstimationCurve,
						bool parCouponMode,
						bool permanent)
		: IborIndex(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::InterpolatedIborIndex(shortIndex, longIndex, calendarDays, QuantLib::Rounding(),
																								overwriteEstimationCurve, parCouponMode));
		}

		BMAIndexWrapper::BMAIndexWrapper(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantLib::Index>& bmaIndex,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
						bool permanent)
		: IborIndex(properties, permanent)
		{
				boost::shared_ptr<QuantLib::BMAIndex> bma = boost::dynamic_pointer_cast<QuantLib::BMAIndex>(bmaIndex);
				OH_REQUIRE(bma, "index " << bmaIndex->name() << " is not a BMAIndex");
				if (h.empty())
						libraryObject_ = boost::shared_ptr<QuantLib::Index>(new QuantExt::BMAIndexWrapper(bma));
				else
						libraryObject_ = boost::shared_ptr<QuantLib::Index>(new QuantExt::BMAIndexWrapper(bma, h));
		}

		QleYoYInflationIndexWrapper::QleYoYInflationIndexWrapper(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
				const boost::shared_ptr<QuantLib::Index>& zeroIndex,
				const QuantLib::Handle<QuantLib::YoYInflationTermStructure>& yoyCurve, bool permanent)
		: Index(properties, permanent) {
				boost::shared_ptr<QuantLib::ZeroInflationIndex> zi = boost::dynamic_pointer_cast<QuantLib::ZeroInflationIndex>(zeroIndex);
				QL_REQUIRE(zi, "index is not a ZeroInflationIndex");
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(new QuantExt::YoYInflationIndexWrapper(zi, yoyCurve));
		}

		GenericIndex::GenericIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& name,
						const QuantLib::Date& expiry,
						bool permanent)
		: Index(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(new QuantExt::GenericIndex(name, expiry));
		}

		CompositeIndex::CompositeIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& name,
						const std::vector<boost::shared_ptr<QuantLib::Index> >& indexes,
						const std::vector<double>& weights,
						bool permanent)
		: Index(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::CompositeIndex(name, indexes, weights));
		}

		EquityIndex2::EquityIndex2(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& familyName,
						const QuantLib::Calendar& fixingCalendar,
						const QuantLib::Currency& currency,
						const QuantLib::Handle<QuantLib::Quote>& spot,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& rateCurve,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& dividendCurve,
						bool permanent)
		: Index(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::EquityIndex2(familyName, fixingCalendar, currency, spot, rateCurve, dividendCurve));
		}

		CompoEquityIndex::CompoEquityIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantExt::EquityIndex2>& source,
						const boost::shared_ptr<QuantExt::FxIndex>& fxIndex,
						const QuantLib::Date& dividendCutoffDate,
						bool permanent)
		: EquityIndex2(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::CompoEquityIndex(source, fxIndex, dividendCutoffDate));
		}

		std::string equityIndexAddDividend(
						const boost::shared_ptr<QuantExt::EquityIndex2>& index,
						const QuantLib::Date& exDate,
						QuantLib::Real rate,
						const QuantLib::Date& payDate,
						const QuantLib::Date& announcementDate,
						bool forceOverwrite) {
				QuantLib::Date pd = payDate == QuantLib::Date() ? exDate : payDate;
				QuantLib::Date ad = announcementDate == QuantLib::Date() ? exDate : announcementDate;
				index->addDividend(QuantExt::Dividend(exDate, index->name(), rate, pd, ad), forceOverwrite);
				return index->name();
		}

		QuantLib::Real equityIndexDividendsBetweenDates(
						const boost::shared_ptr<QuantExt::EquityIndex2>& index,
						const QuantLib::Date& startDate,
						const QuantLib::Date& endDate) {
				return index->dividendsBetweenDates(startDate, endDate);
		}

		BondIndex::BondIndex(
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
						bool permanent)
		: Index(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::BondIndex(securityName, dirty, relative, fixingCalendar, bond, discountCurve,
																		defaultCurve, recoveryRate, securitySpread, incomeCurve,
																		conditionalOnSurvival, issueDate));
		}

		BondFuturesIndex::BondFuturesIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& futureContract,
						const QuantLib::Date& expiryDate,
						const boost::shared_ptr<QuantLib::Bond>& ctd,
						QuantLib::Real conversionFactor,
						bool dirty,
						bool permanent)
		: Index(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::BondFuturesIndex(futureContract, expiryDate, ctd, conversionFactor, dirty));
		}

		BondFutureQuote::BondFutureQuote(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const boost::shared_ptr<QuantExt::BondFuturesIndex>& index,
						bool permanent)
		: Quote(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Quote>(new QuantExt::BondFutureQuote(index));
		}

		ConstantMaturityBondIndex::ConstantMaturityBondIndex(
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
						bool permanent)
		: InterestRateIndex(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::ConstantMaturityBondIndex(familyName, tenor, settlementDays, currency, fixingCalendar,
																										dayCounter, convention, endOfMonth, bond));
		}

#define QLE_CPI_WRAPPER(NAME) \
		Qle##NAME::Qle##NAME(const boost::shared_ptr<ObjectHandler::ValueObject>& properties, bool permanent) \
		: Index(properties, permanent) { \
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(new QuantExt::NAME()); \
		}

		QLE_CPI_WRAPPER(BEHICP)
		QLE_CPI_WRAPPER(CACPI)
		QLE_CPI_WRAPPER(DECPI)
		QLE_CPI_WRAPPER(DKCPI)
		QLE_CPI_WRAPPER(ESCPI)
		QLE_CPI_WRAPPER(FRCPI)
		QLE_CPI_WRAPPER(SECPI)

#undef QLE_CPI_WRAPPER

		CommoditySpotIndex::CommoditySpotIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& underlyingName,
						const QuantLib::Calendar& fixingCalendar,
						bool permanent)
		: Index(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::CommoditySpotIndex(underlyingName, fixingCalendar));
		}

		CommodityFuturesIndex::CommodityFuturesIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& underlyingName,
						const QuantLib::Date& expiryDate,
						const QuantLib::Calendar& fixingCalendar,
						bool keepDays,
						bool permanent)
		: Index(properties, permanent)
		{
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::CommodityFuturesIndex(underlyingName, expiryDate, fixingCalendar, keepDays));
		}

		OffPeakPowerIndex::OffPeakPowerIndex(
						const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::string& underlyingName,
						const QuantLib::Date& expiryDate,
						const boost::shared_ptr<QuantLib::Index>& offPeakIndex,
						const boost::shared_ptr<QuantLib::Index>& peakIndex,
						QuantLib::Real offPeakHours,
						const QuantLib::Calendar& peakCalendar,
						const QuantLib::Handle<QuantExt::PriceTermStructure>& priceCurve,
						bool permanent)
		: Index(properties, permanent)
		{
				boost::shared_ptr<QuantExt::CommodityFuturesIndex> offPeak =
						boost::dynamic_pointer_cast<QuantExt::CommodityFuturesIndex>(offPeakIndex);
				boost::shared_ptr<QuantExt::CommodityFuturesIndex> peak =
						boost::dynamic_pointer_cast<QuantExt::CommodityFuturesIndex>(peakIndex);
				QL_REQUIRE(offPeak, "OffPeakIndex is not a CommodityFuturesIndex");
				QL_REQUIRE(peak, "PeakIndex is not a CommodityFuturesIndex");
				libraryObject_ = boost::shared_ptr<QuantLib::Index>(
						new QuantExt::OffPeakPowerIndex(underlyingName, expiryDate, offPeak, peak, offPeakHours, peakCalendar, priceCurve));
		}

}
