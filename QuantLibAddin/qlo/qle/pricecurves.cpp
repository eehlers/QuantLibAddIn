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

#include <qlo/qle/pricecurves.hpp>

#include <ql/math/interpolations/linearinterpolation.hpp>
#include <ql/math/interpolations/loginterpolation.hpp>
#include <ql/math/interpolations/backwardflatinterpolation.hpp>
#include <ql/math/interpolations/cubicinterpolation.hpp>
#include <qle/termstructures/flatcorrelation.hpp>
#include <qle/termstructures/interpolatedcorrelationcurve.hpp>
#include <qle/termstructures/spreadedcorrelationcurve.hpp>
#include <qle/termstructures/pricecurve.hpp>
#include <qle/termstructures/spreadedpricetermstructure.hpp>
#include <qle/termstructures/crosscurrencypricetermstructure.hpp>
#include <qle/termstructures/pricetermstructureadapter.hpp>

using boost::shared_ptr;

namespace QuantLibAddin {

		namespace {
				typedef shared_ptr<QuantLib::Extrapolator> ExtPtr;
				std::vector<QuantLib::Time> toTimes(const std::vector<QuantLib::Date>& dates,
						const QuantLib::DayCounter& dc, const QuantLib::Date& ref) {
						std::vector<QuantLib::Time> t;
						for (const auto& d : dates)
								t.push_back(dc.yearFraction(ref, d));
						return t;
				}
		}

		QleFlatCorrelation::QleFlatCorrelation(const QleProps& properties, const QuantLib::Date& referenceDate,
				const QleQuoteHandle& correlation, const QuantLib::DayCounter& dayCounter, bool permanent)
		: CorrelationTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::FlatCorrelation(referenceDate, correlation, dayCounter));
		}

		QleFlatCorrelationSettlementDays::QleFlatCorrelationSettlementDays(const QleProps& properties,
				QuantLib::Natural settlementDays, const QuantLib::Calendar& calendar, const QleQuoteHandle& correlation,
				const QuantLib::DayCounter& dayCounter, bool permanent)
		: CorrelationTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::FlatCorrelation(settlementDays, calendar, correlation, dayCounter));
		}

		QleInterpolatedCorrelationCurve::QleInterpolatedCorrelationCurve(const QleProps& properties,
				const std::vector<QuantLib::Date>& dates, const std::vector<QleQuoteHandle>& correlations,
				const QuantLib::DayCounter& dayCounter, const QuantLib::Calendar& calendar,
				const std::string& interpolation, bool permanent)
		: CorrelationTermStructure(properties, permanent) {
				QL_REQUIRE(!dates.empty(), "no dates given");
				std::vector<QuantLib::Time> times = toTimes(dates, dayCounter, QuantLib::Settings::instance().evaluationDate());
				if (interpolation == "Linear")
						libraryObject_ = ExtPtr(new QuantExt::PiecewiseLinearCorrelationCurve(times, correlations, dayCounter, calendar));
				else if (interpolation == "BackwardFlat")
						libraryObject_ = ExtPtr(new QuantExt::BackwardFlatCorrelationCurve(times, correlations, dayCounter, calendar));
				else
						QL_FAIL("unknown interpolation '" << interpolation << "' (Linear, BackwardFlat)");
		}

		QleSpreadedCorrelationCurve::QleSpreadedCorrelationCurve(const QleProps& properties,
				const QleCorrHandle& reference, const std::vector<QuantLib::Date>& dates,
				const std::vector<QleQuoteHandle>& spreads, bool useAtmReferenceOnly, bool permanent)
		: CorrelationTermStructure(properties, permanent) {
				QL_REQUIRE(!reference.empty(), "empty reference correlation");
				std::vector<QuantLib::Time> times = toTimes(dates, reference->dayCounter(), reference->referenceDate());
				libraryObject_ = ExtPtr(new QuantExt::SpreadedCorrelationCurve(reference, times, spreads, useAtmReferenceOnly));
		}

		QleNegativeCorrelation::QleNegativeCorrelation(const QleProps& properties, const QleCorrHandle& source,
				bool permanent)
		: CorrelationTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::NegativeCorrelationTermStructure(source));
		}

		QleCorrelationValue::QleCorrelationValue(const QleProps& properties, const QleCorrHandle& correlation,
				const QuantLib::Date& date, QuantLib::Real strike, bool permanent)
		: Quote(properties, permanent) {
				QL_REQUIRE(!correlation.empty(), "empty correlation term structure");
				QuantLib::Time t = correlation->timeFromReference(date);
				libraryObject_ = shared_ptr<QuantLib::Quote>(new QuantExt::CorrelationValue(correlation, t, strike));
		}

		std::vector<QuantLib::Real> qleCorrelationTSCorrelation(const QleCorrHandle& correlation,
				const std::vector<QuantLib::Date>& dates, QuantLib::Real strike, bool extrapolate) {
				QL_REQUIRE(!correlation.empty(), "empty correlation term structure");
				std::vector<QuantLib::Real> r;
				for (const auto& d : dates)
						r.push_back(correlation->correlation(d, strike, extrapolate));
				return r;
		}

		QleInterpolatedPriceCurve::QleInterpolatedPriceCurve(const QleProps& properties,
				const QuantLib::Date& referenceDate, const std::vector<QuantLib::Date>& dates,
				const std::vector<QleQuoteHandle>& prices, const QuantLib::DayCounter& dayCounter,
				const QuantLib::Currency& currency, const std::string& interpolation, bool permanent)
		: PriceTermStructure(properties, permanent) {
				if (interpolation == "Linear")
						libraryObject_ = ExtPtr(new QuantExt::InterpolatedPriceCurve<QuantLib::Linear>(
								referenceDate, dates, prices, dayCounter, currency));
				else if (interpolation == "LogLinear")
						libraryObject_ = ExtPtr(new QuantExt::InterpolatedPriceCurve<QuantLib::LogLinear>(
								referenceDate, dates, prices, dayCounter, currency));
				else if (interpolation == "BackwardFlat")
						libraryObject_ = ExtPtr(new QuantExt::InterpolatedPriceCurve<QuantLib::BackwardFlat>(
								referenceDate, dates, prices, dayCounter, currency));
				else if (interpolation == "Cubic")
						libraryObject_ = ExtPtr(new QuantExt::InterpolatedPriceCurve<QuantLib::Cubic>(
								referenceDate, dates, prices, dayCounter, currency));
				else
						QL_FAIL("unknown interpolation '" << interpolation << "' (Linear, LogLinear, BackwardFlat, Cubic)");
		}

		QleSpreadedPriceTermStructure::QleSpreadedPriceTermStructure(const QleProps& properties,
				const QlePriceHandle& reference, const std::vector<QuantLib::Date>& dates,
				const std::vector<QleQuoteHandle>& spreads, const std::string& rollDown,
				const std::string& interpolation, bool permanent)
		: PriceTermStructure(properties, permanent) {
				QL_REQUIRE(!reference.empty(), "empty reference price curve");
				QuantExt::PriceCurveRollDown rd;
				if (rollDown == "Forward") rd = QuantExt::PriceCurveRollDown::Forward;
				else if (rollDown == "Spot") rd = QuantExt::PriceCurveRollDown::Spot;
				else QL_FAIL("unknown roll down '" << rollDown << "' (Forward, Spot)");
				std::vector<QuantLib::Time> times = toTimes(dates, reference->dayCounter(), reference->referenceDate());
				libraryObject_ = ExtPtr(new QuantExt::SpreadedPriceTermStructure(reference, times, spreads, rd, interpolation));
		}

		QleCrossCurrencyPriceTermStructure::QleCrossCurrencyPriceTermStructure(const QleProps& properties,
				const QuantLib::Date& referenceDate, const QlePriceHandle& basePrice, const QleQuoteHandle& fxSpot,
				const QleYtsHandle& baseYts, const QleYtsHandle& yts, const QuantLib::Currency& currency, bool permanent)
		: PriceTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::CrossCurrencyPriceTermStructure(
						referenceDate, basePrice, fxSpot, baseYts, yts, currency));
		}

		QleCrossCurrencyPriceTermStructureSettlementDays::QleCrossCurrencyPriceTermStructureSettlementDays(
				const QleProps& properties, QuantLib::Natural settlementDays, const QlePriceHandle& basePrice,
				const QleQuoteHandle& fxSpot, const QleYtsHandle& baseYts, const QleYtsHandle& yts,
				const QuantLib::Currency& currency, bool permanent)
		: PriceTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::CrossCurrencyPriceTermStructure(
						settlementDays, basePrice, fxSpot, baseYts, yts, currency));
		}

		QlePriceTermStructureAdapterSpotQuote::QlePriceTermStructureAdapterSpotQuote(const QleProps& properties,
				const QlePriceHandle& priceCurve, const QleYtsHandle& discount, const QleQuoteHandle& spotQuote, bool permanent)
		: YieldTermStructure(properties, permanent) {
				QL_REQUIRE(!priceCurve.empty(), "empty price curve");
				QL_REQUIRE(!discount.empty(), "empty discount curve");
				libraryObject_ = ExtPtr(new QuantExt::PriceTermStructureAdapter(
						priceCurve.currentLink(), discount.currentLink(), spotQuote));
		}

		QlePriceTermStructureAdapter::QlePriceTermStructureAdapter(const QleProps& properties,
				const QlePriceHandle& priceCurve, const QleYtsHandle& discount, QuantLib::Natural spotDays,
				const QuantLib::Calendar& spotCalendar, bool permanent)
		: YieldTermStructure(properties, permanent) {
				QL_REQUIRE(!priceCurve.empty(), "empty price curve");
				QL_REQUIRE(!discount.empty(), "empty discount curve");
				libraryObject_ = ExtPtr(new QuantExt::PriceTermStructureAdapter(
						priceCurve.currentLink(), discount.currentLink(), spotDays, spotCalendar));
		}

		QleDerivedPriceQuote::QleDerivedPriceQuote(const QleProps& properties, const QlePriceHandle& priceCurve,
				const QuantLib::Date& date, bool permanent)
		: Quote(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Quote>(new QuantExt::DerivedPriceQuote(priceCurve, date));
		}

		std::vector<QuantLib::Real> qlePriceTSPrice(const QlePriceHandle& priceCurve,
				const std::vector<QuantLib::Date>& dates, bool extrapolate) {
				QL_REQUIRE(!priceCurve.empty(), "empty price curve");
				std::vector<QuantLib::Real> r;
				for (const auto& d : dates)
						r.push_back(priceCurve->price(d, extrapolate));
				return r;
		}

}
