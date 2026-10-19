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

#include <qlo/qle/yieldtermstructures.hpp>

#include <qle/termstructures/discountratiomodifiedcurve.hpp>
#include <qle/termstructures/interpolateddiscountcurve.hpp>
#include <qle/termstructures/interpolateddiscountcurve2.hpp>
#include <qle/termstructures/spreadeddiscountcurve.hpp>
#include <qle/termstructures/yieldplusdefaultyieldtermstructure.hpp>
#include <qle/termstructures/weightedyieldtermstructure.hpp>
#include <qle/termstructures/bondyieldshiftedcurvetermstructure.hpp>
#include <qle/termstructures/effectivebonddiscountcurve.hpp>
#include <qle/termstructures/iborfallbackcurve.hpp>
#include <qle/termstructures/impliedtermstructure.hpp>
#include <qle/termstructures/flatforwarddividendcurve.hpp>
#include <qle/indexes/dividendmanager.hpp>
#include <qle/termstructures/equityannounceddividendcurve.hpp>

#include <set>

using ObjectHandler::ValueObject;
using boost::shared_ptr;

namespace QuantLibAddin {

		namespace {
				template <class I> I toInterpolation(const std::string& s) {
						if (s == "LogLinear") return I::logLinear;
						if (s == "LinearZero") return I::linearZero;
						if (s == "LogCubic") return I::logCubic;
						QL_FAIL("unknown interpolation '" << s << "' (LogLinear, LinearZero, LogCubic)");
				}
				template <class E> E toExtrapolation(const std::string& s) {
						if (s == "FlatFwd") return E::flatFwd;
						if (s == "FlatZero") return E::flatZero;
						QL_FAIL("unknown extrapolation '" << s << "' (FlatFwd, FlatZero)");
				}
				std::vector<QuantLib::Time> toTimes(const std::vector<QuantLib::Date>& dates,
																						const QuantLib::DayCounter& dc,
																						const QuantLib::Date& ref) {
						std::vector<QuantLib::Time> t;
						for (const auto& d : dates)
								t.push_back(dc.yearFraction(ref, d));
						return t;
				}
		}

		QleDiscountRatioModifiedCurve::QleDiscountRatioModifiedCurve(
				const shared_ptr<ValueObject>& properties,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& baseCurve,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& numCurve,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& denCurve,
				bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(
						new QuantExt::DiscountRatioModifiedCurve(baseCurve, numCurve, denCurve));
		}

		QleInterpolatedDiscountCurve::QleInterpolatedDiscountCurve(
				const shared_ptr<ValueObject>& properties,
				const std::vector<QuantLib::Date>& dates,
				const std::vector<QuantLib::Handle<QuantLib::Quote> >& quotes,
				QuantLib::Natural settlementDays,
				const QuantLib::Calendar& calendar,
				const QuantLib::DayCounter& dayCounter,
				const std::string& interpolation,
				const std::string& extrapolation,
				bool permanent)
		: YieldTermStructure(properties, permanent) {
				QL_REQUIRE(dates.size() == quotes.size(), "dates (" << dates.size() << ") and quotes ("
									 << quotes.size() << ") differ in size");
				typedef QuantExt::InterpolatedDiscountCurve C;
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(new C(dates, quotes, settlementDays,
						calendar, dayCounter, toInterpolation<C::Interpolation>(interpolation),
						toExtrapolation<C::Extrapolation>(extrapolation)));
		}

		QleInterpolatedDiscountCurve2::QleInterpolatedDiscountCurve2(
				const shared_ptr<ValueObject>& properties,
				const std::vector<QuantLib::Date>& dates,
				const std::vector<QuantLib::Handle<QuantLib::Quote> >& quotes,
				const QuantLib::DayCounter& dayCounter,
				const std::string& interpolation,
				const std::string& extrapolation,
				bool permanent)
		: YieldTermStructure(properties, permanent) {
				QL_REQUIRE(dates.size() == quotes.size(), "dates (" << dates.size() << ") and quotes ("
									 << quotes.size() << ") differ in size");
				typedef QuantExt::InterpolatedDiscountCurve2 C;
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(new C(dates, quotes, dayCounter,
						toInterpolation<C::Interpolation>(interpolation),
						toExtrapolation<C::Extrapolation>(extrapolation)));
		}

		QleSpreadedDiscountCurve::QleSpreadedDiscountCurve(
				const shared_ptr<ValueObject>& properties,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& referenceCurve,
				const std::vector<QuantLib::Date>& dates,
				const std::vector<QuantLib::Handle<QuantLib::Quote> >& quotes,
				const std::string& interpolation,
				const std::string& extrapolation,
				bool permanent)
		: YieldTermStructure(properties, permanent) {
				QL_REQUIRE(dates.size() == quotes.size(), "dates (" << dates.size() << ") and quotes ("
									 << quotes.size() << ") differ in size");
				QL_REQUIRE(!referenceCurve.empty(), "reference curve is empty");
				typedef QuantExt::SpreadedDiscountCurve C;
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(new C(referenceCurve,
						toTimes(dates, referenceCurve->dayCounter(), referenceCurve->referenceDate()), quotes,
						toInterpolation<C::Interpolation>(interpolation),
						toExtrapolation<C::Extrapolation>(extrapolation)));
		}

		QleWeightedYieldTermStructure::QleWeightedYieldTermStructure(
				const shared_ptr<ValueObject>& properties,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& yts1,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& yts2,
				QuantLib::Real w1,
				QuantLib::Real w2,
				bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(
						new QuantExt::WeightedYieldTermStructure(yts1, yts2, w1, w2));
		}

		QleBondYieldShiftedCurveSpread::QleBondYieldShiftedCurveSpread(
				const shared_ptr<ValueObject>& properties,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& originalCurve,
				QuantLib::Real bondSpread, QuantLib::Real duration, bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(
						new QuantExt::BondYieldShiftedCurveTermStructure(originalCurve, bondSpread, duration));
		}

		QleBondYieldShiftedCurve::QleBondYieldShiftedCurve(
				const shared_ptr<ValueObject>& properties,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& originalCurve,
				const std::vector<QuantLib::Real>& bondYields,
				const std::vector<QuantLib::Real>& bondDurations,
				bool permanent)
		: YieldTermStructure(properties, permanent) {
				QL_REQUIRE(!bondYields.empty() && bondYields.size() == bondDurations.size(),
									 "bond yields (" << bondYields.size() << ") and durations (" << bondDurations.size()
									 << ") must be non-empty and of equal size");
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(
						new QuantExt::BondYieldShiftedCurveTermStructure(originalCurve, bondYields, bondDurations));
		}

		QleEffectiveBondDiscountCurve::QleEffectiveBondDiscountCurve(
				const shared_ptr<ValueObject>& properties,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& reference,
				const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& credit,
				const QuantLib::Handle<QuantLib::Quote>& securitySpread,
				const QuantLib::Handle<QuantLib::Quote>& recoveryRate,
				bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(
						new QuantExt::EffectiveBondDiscountCurve(reference, credit, securitySpread, recoveryRate));
		}

		QleSpreadedIndexYieldCurve::QleSpreadedIndexYieldCurve(
				const shared_ptr<ValueObject>& properties,
				const shared_ptr<QuantLib::IborIndex>& originalIndex,
				const shared_ptr<QuantLib::IborIndex>& referenceIndex,
				QuantLib::Real spread,
				bool spreadOnReference,
				bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(
						new QuantExt::SpreadedIndexYieldCurve(originalIndex, referenceIndex, spread, spreadOnReference));
		}

		QleIborFallbackCurve::QleIborFallbackCurve(
				const shared_ptr<ValueObject>& properties,
				const shared_ptr<QuantLib::IborIndex>& originalIndex,
				const shared_ptr<QuantLib::OvernightIndex>& rfrIndex,
				QuantLib::Real spread,
				const QuantLib::Date& switchDate,
				bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(
						new QuantExt::IborFallbackCurve(originalIndex, rfrIndex, spread, switchDate));
		}

		QleImpliedTermStructureTime::QleImpliedTermStructureTime(const shared_ptr<ValueObject>& properties,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& curve, QuantLib::Real referenceTime, bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(new QuantExt::ImpliedTermStructure(curve, referenceTime));
		}

		QleImpliedTermStructure::QleImpliedTermStructure(
				const shared_ptr<ValueObject>& properties,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& curve,
				const QuantLib::Date& referenceDate,
				bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(
						new QuantExt::ImpliedTermStructure(curve, referenceDate));
		}

		QleFlatForwardDividendCurve::QleFlatForwardDividendCurve(
				const shared_ptr<ValueObject>& properties,
				const QuantLib::Date& asof,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& dividendCurve,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& forecastCurve,
				bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(
						new QuantExt::FlatForwardDividendCurve(asof, dividendCurve, forecastCurve));
		}

		std::vector<QuantLib::Real> qleEquityAnnouncedDividends(
				const QuantLib::Date& referenceDate,
				const std::vector<QuantLib::Date>& exDates,
				const std::vector<QuantLib::Date>& payDates,
				const std::vector<QuantLib::Real>& amounts,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve,
				const QuantLib::DayCounter& dayCounter,
				const std::vector<QuantLib::Date>& dates) {
				QL_REQUIRE(exDates.size() == amounts.size() && payDates.size() == amounts.size(),
									 "ex dates, pay dates and amounts must have equal size");
				std::set<QuantExt::Dividend> divs;
				for (QuantLib::Size i = 0; i < amounts.size(); ++i)
						divs.insert(QuantExt::Dividend(exDates[i], "", amounts[i], payDates[i], QuantLib::Date()));
				QuantLib::DayCounter dc = dayCounter.empty() ? discountCurve->dayCounter() : dayCounter;
				QuantExt::EquityAnnouncedDividendCurve curve(referenceDate, divs, discountCurve, QuantLib::NullCalendar(), dc);
				std::vector<QuantLib::Real> res;
				for (const auto& d : dates)
						res.push_back(curve.discountedFutureDividends(curve.timeFromReference(d)));
				return res;
		}

		QleYieldPlusDefaultCurve::QleYieldPlusDefaultCurve(const shared_ptr<ValueObject>& properties,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& yts,
				const std::vector<QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure> >& df,
				const std::vector<QuantLib::Handle<QuantLib::Quote> >& rr, const std::vector<QuantLib::Real>& weights, bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(new QuantExt::YieldPlusDefaultYieldTermStructure(yts, df, rr, weights));
		}

}
