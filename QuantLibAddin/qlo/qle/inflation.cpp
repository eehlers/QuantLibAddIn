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

#include <qlo/qle/inflation.hpp>
#include <qle/termstructures/inflation/interpolatedcpiinflationcurve.hpp>
#include <qle/termstructures/inflation/constantcpivolatility.hpp>
#include <qle/termstructures/inflation/cpipricevolatilitysurface.hpp>
#include <qle/pricingengines/cpibacheliercapfloorengine.hpp>
#include <qle/pricingengines/cpiblackcapfloorengine.hpp>

#include <ql/indexes/inflationindex.hpp>
#include <ql/math/interpolations/linearinterpolation.hpp>
#include <ql/math/interpolations/bilinearinterpolation.hpp>
#include <ql/termstructures/inflation/interpolatedzeroinflationcurve.hpp>
#include <ql/termstructures/inflation/interpolatedyoyinflationcurve.hpp>
#include <ql/termstructures/volatility/inflation/constantcpivolatility.hpp>
#include <qle/termstructures/dynamicstype.hpp>
#include <qle/termstructures/spreadedinflationcurve.hpp>
#include <qle/termstructures/zeroinflationcurveobservermoving.hpp>
#include <qle/termstructures/yoyinflationcurveobservermoving.hpp>
#include <qle/termstructures/interpolatedcpivolatilitysurface.hpp>
#include <qle/termstructures/spreadedcpivolatilitysurface.hpp>
#include <qle/termstructures/spreadedyoyvolsurface.hpp>
#include <qle/termstructures/dynamicyoyoptionletvolatilitystructure.hpp>
#include <qle/termstructures/strippedyoyinflationoptionletvol.hpp>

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
				QuantLib::VolatilityType toVolType(const std::string& s) {
						if (s == "Normal") return QuantLib::Normal;
						if (s == "ShiftedLognormal" || s == "Lognormal") return QuantLib::ShiftedLognormal;
						QL_FAIL("unknown volatility type '" << s << "' (Normal, ShiftedLognormal)");
				}
				QuantExt::ReactionToTimeDecay toDecay(const std::string& s) {
						if (s == "ConstantVariance") return QuantExt::ConstantVariance;
						if (s == "ForwardForwardVariance") return QuantExt::ForwardForwardVariance;
						QL_FAIL("unknown decay mode '" << s << "' (ConstantVariance, ForwardForwardVariance)");
				}
				std::vector<std::vector<QleQuoteHandle> > toQuotes(const QuantLib::Matrix& m) {
						std::vector<std::vector<QleQuoteHandle> > q(m.rows());
						for (QuantLib::Size i = 0; i < m.rows(); ++i)
								for (QuantLib::Size j = 0; j < m.columns(); ++j)
										q[i].push_back(QleQuoteHandle(shared_ptr<QuantLib::Quote>(new QuantLib::SimpleQuote(m[i][j]))));
						return q;
				}
		}

		QleInterpolatedZeroInflationCurve::QleInterpolatedZeroInflationCurve(const QleProps& properties,
				const QuantLib::Date& referenceDate, const std::vector<QuantLib::Date>& dates,
				const std::vector<QuantLib::Real>& rates, QuantLib::Frequency frequency,
				const QuantLib::DayCounter& dayCounter, bool permanent)
		: ZeroInflationTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantLib::InterpolatedZeroInflationCurve<QuantLib::Linear>(
						referenceDate, dates, rates, frequency, dayCounter));
		}

		QleInterpolatedYoYInflationCurve::QleInterpolatedYoYInflationCurve(const QleProps& properties,
				const QuantLib::Date& referenceDate, const std::vector<QuantLib::Date>& dates,
				const std::vector<QuantLib::Real>& rates, QuantLib::Frequency frequency,
				const QuantLib::DayCounter& dayCounter, bool permanent)
		: YoYInflationTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantLib::InterpolatedYoYInflationCurve<QuantLib::Linear>(
						referenceDate, dates, rates, frequency, dayCounter));
		}

		QleSpreadedZeroInflationCurve::QleSpreadedZeroInflationCurve(const QleProps& properties,
				const QleZeroInflHandle& reference, const std::vector<QuantLib::Date>& dates,
				const std::vector<QleQuoteHandle>& spreads, bool permanent)
		: ZeroInflationTermStructure(properties, permanent) {
				QL_REQUIRE(!reference.empty(), "empty reference curve");
				std::vector<QuantLib::Time> times = toTimes(dates, reference->dayCounter(), reference->referenceDate());
				libraryObject_ = ExtPtr(new QuantExt::SpreadedZeroInflationCurve(reference, times, spreads));
		}

		QleSpreadedYoYInflationCurve::QleSpreadedYoYInflationCurve(const QleProps& properties,
				const QleYoYInflHandle& reference, const std::vector<QuantLib::Date>& dates,
				const std::vector<QleQuoteHandle>& spreads, bool permanent)
		: YoYInflationTermStructure(properties, permanent) {
				QL_REQUIRE(!reference.empty(), "empty reference curve");
				std::vector<QuantLib::Time> times = toTimes(dates, reference->dayCounter(), reference->referenceDate());
				libraryObject_ = ExtPtr(new QuantExt::SpreadedYoYInflationCurve(reference, times, spreads));
		}

		QleZeroInflationCurveObserverMoving::QleZeroInflationCurveObserverMoving(const QleProps& properties,
				QuantLib::Natural settlementDays, const QuantLib::Calendar& calendar, const QuantLib::DayCounter& dayCounter,
				const QuantLib::Period& observationLag, QuantLib::Frequency frequency,
				const std::vector<QuantLib::Period>& tenors, const std::vector<QleQuoteHandle>& rates, bool permanent)
		: ZeroInflationTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::ZeroInflationCurveObserverMoving<QuantLib::Linear>(
						settlementDays, calendar, dayCounter, 0, observationLag, frequency, false, tenors, rates));
		}

		QleYoYInflationCurveObserverMoving::QleYoYInflationCurveObserverMoving(const QleProps& properties,
				QuantLib::Natural settlementDays, const QuantLib::Calendar& calendar, const QuantLib::DayCounter& dayCounter,
				const QuantLib::Period& observationLag, QuantLib::Frequency frequency,
				const std::vector<QuantLib::Period>& tenors, const std::vector<QleQuoteHandle>& rates, bool permanent)
		: YoYInflationTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::YoYInflationCurveObserverMoving<QuantLib::Linear>(
						settlementDays, calendar, dayCounter, 0, observationLag, frequency, false, tenors, rates));
		}

		QleConstantCPIVolatility::QleConstantCPIVolatility(const QleProps& properties, const QleQuoteHandle& vol,
				QuantLib::Natural settlementDays, const QuantLib::Calendar& calendar,
				QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
				const QuantLib::Period& observationLag, QuantLib::Frequency frequency, bool permanent)
		: CPIVolatilitySurface(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantLib::ConstantCPIVolatility(vol, settlementDays, calendar, bdc,
						dayCounter, observationLag, frequency, false));
		}

		QleInterpolatedCPIInflationCurve::QleInterpolatedCPIInflationCurve(const QleProps& properties, const QuantLib::Date& referenceDate,
				const std::vector<QuantLib::Date>& dates, const std::vector<QuantLib::Real>& cpis, QuantLib::Frequency frequency,
				const QuantLib::DayCounter& dayCounter, bool permanent)
		: ZeroInflationTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::InterpolatedCPIInflationCurve<QuantLib::Linear>(
						referenceDate, dates, cpis, frequency, dayCounter));
		}

		QleConstantCPIVolatilityExt::QleConstantCPIVolatilityExt(const QleProps& properties, QuantLib::Real vol, QuantLib::Natural settlementDays,
				const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
				const QuantLib::Period& observationLag, QuantLib::Frequency frequency, bool indexIsInterpolated,
				const QuantLib::Date& capFloorStartDate, QuantLib::VolatilityType volType, QuantLib::Real displacement, bool permanent)
		: CPIVolatilitySurface(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::ConstantCPIVolatility(vol, settlementDays, calendar, bdc, dayCounter,
						observationLag, frequency, indexIsInterpolated, capFloorStartDate, volType, displacement));
		}

		QleInterpolatedCPIVolatilitySurface::QleInterpolatedCPIVolatilitySurface(const QleProps& properties,
				const std::vector<QuantLib::Period>& optionTenors, const std::vector<QuantLib::Real>& strikes,
				const QuantLib::Matrix& vols, const shared_ptr<QuantLib::Index>& index,
				QuantLib::Natural settlementDays, const QuantLib::Calendar& calendar,
				QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
				const QuantLib::Period& observationLag, const QuantLib::Date& capFloorStartDate,
				const std::string& volatilityType, QuantLib::Real displacement, bool permanent)
		: CPIVolatilitySurface(properties, permanent) {
				shared_ptr<QuantLib::ZeroInflationIndex> zii = boost::dynamic_pointer_cast<QuantLib::ZeroInflationIndex>(index);
				QL_REQUIRE(zii, "index is not a ZeroInflationIndex");
				QL_REQUIRE(vols.rows() == optionTenors.size() && vols.columns() == strikes.size(),
						"vols matrix must be option tenors x strikes");
				libraryObject_ = ExtPtr(new QuantExt::InterpolatedCPIVolatilitySurface<QuantLib::Bilinear>(
						optionTenors, strikes, toQuotes(vols), zii, false, settlementDays, calendar, bdc, dayCounter,
						observationLag, capFloorStartDate, QuantLib::Bilinear(), toVolType(volatilityType), displacement));
		}

		QleCPIPriceVolatilitySurface::QleCPIPriceVolatilitySurface(const QleProps& properties,
				const std::string& priceQuotePreference, const QuantLib::Period& observationLag,
				const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
				const shared_ptr<QuantLib::Index>& index, const QleZeroInflHandle& inflationCurve,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve,
				const std::vector<QuantLib::Real>& capStrikes, const std::vector<QuantLib::Real>& floorStrikes,
				const std::vector<QuantLib::Period>& maturities, const QuantLib::Matrix& capPrices,
				const QuantLib::Matrix& floorPrices, bool bachelier, bool quotedInstrumentsAreInterpolated,
				const QuantLib::Date& capFloorStartDate, bool permanent)
		: CPIVolatilitySurface(properties, permanent) {
				shared_ptr<QuantLib::ZeroInflationIndex> zii = boost::dynamic_pointer_cast<QuantLib::ZeroInflationIndex>(index);
				QL_REQUIRE(zii, "index is not a ZeroInflationIndex");
				zii = boost::dynamic_pointer_cast<QuantLib::ZeroInflationIndex>(zii->clone(inflationCurve));
				QuantExt::PriceQuotePreference pref;
				if (priceQuotePreference == "Cap") pref = QuantExt::Cap;
				else if (priceQuotePreference == "Floor") pref = QuantExt::Floor;
				else if (priceQuotePreference == "CapFloor") pref = QuantExt::CapFloor;
				else QL_FAIL("unknown price quote preference '" << priceQuotePreference << "' (Cap, Floor, CapFloor)");
				shared_ptr<QuantExt::CPICapFloorEngine> engine;
				if (bachelier)
						engine = boost::make_shared<QuantExt::CPIBachelierCapFloorEngine>(discountCurve, QleCPIVolHandle());
				else
						engine = boost::make_shared<QuantExt::CPIBlackCapFloorEngine>(discountCurve, QleCPIVolHandle());
				libraryObject_ = ExtPtr(new QuantExt::CPIPriceVolatilitySurface<QuantLib::Linear, QuantLib::Linear>(
						pref, observationLag, calendar, bdc, dayCounter, zii, discountCurve, capStrikes, floorStrikes,
						maturities, capPrices, floorPrices, engine, quotedInstrumentsAreInterpolated, capFloorStartDate,
						false, true, true, bachelier ? QuantLib::Normal : QuantLib::ShiftedLognormal, 0.0));
		}

		QleSpreadedCPIVolatilitySurface::QleSpreadedCPIVolatilitySurface(const QleProps& properties,
				const QleCPIVolHandle& baseVol, const std::vector<QuantLib::Date>& optionDates,
				const std::vector<QuantLib::Real>& strikes, const QuantLib::Matrix& spreads, bool permanent)
		: CPIVolatilitySurface(properties, permanent) {
				shared_ptr<QuantExt::CPIVolatilitySurface> b =
						boost::dynamic_pointer_cast<QuantExt::CPIVolatilitySurface>(baseVol.currentLink());
				QL_REQUIRE(b, "base vol must be a QuantExt CPI volatility surface (e.g. qleInterpolatedCPIVolatilitySurface)");
				libraryObject_ = ExtPtr(new QuantExt::SpreadedCPIVolatilitySurface(
						QuantLib::Handle<QuantExt::CPIVolatilitySurface>(b), optionDates, strikes, toQuotes(spreads)));
		}

		QleConstantYoYOptionletVolatility::QleConstantYoYOptionletVolatility(const QleProps& properties,
				QuantLib::Volatility vol, QuantLib::Natural settlementDays, const QuantLib::Calendar& calendar,
				QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
				const QuantLib::Period& observationLag, QuantLib::Frequency frequency,
				const std::string& volatilityType, QuantLib::Real displacement, bool permanent)
		: YoYOptionletVolatilitySurface(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantLib::ConstantYoYOptionletVolatility(vol, settlementDays, calendar, bdc,
						dayCounter, observationLag, frequency, false, -1.0, 100.0, toVolType(volatilityType), displacement));
		}

		QleSpreadedYoYVolatilitySurface::QleSpreadedYoYVolatilitySurface(const QleProps& properties,
				const QleYoYVolHandle& baseVol, const std::vector<QuantLib::Date>& optionDates,
				const std::vector<QuantLib::Real>& strikes, const QuantLib::Matrix& spreads, bool permanent)
		: YoYOptionletVolatilitySurface(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::SpreadedYoYVolatilitySurface(baseVol, optionDates, strikes, toQuotes(spreads)));
		}

		QleDynamicYoYOptionletVolatilitySurface::QleDynamicYoYOptionletVolatilitySurface(const QleProps& properties,
				const QleYoYVolHandle& source, const std::string& decayMode, bool permanent)
		: YoYOptionletVolatilitySurface(properties, permanent) {
				QL_REQUIRE(!source.empty(), "empty source vol");
				libraryObject_ = ExtPtr(new QuantExt::DynamicYoYOptionletVolatilitySurface(source.currentLink(), toDecay(decayMode)));
		}

		QleStrippedYoYInflationOptionletVol::QleStrippedYoYInflationOptionletVol(const QleProps& properties,
				QuantLib::Natural settlementDays, const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention bdc,
				const QuantLib::DayCounter& dayCounter, const QuantLib::Period& observationLag,
				QuantLib::Frequency frequency, const std::vector<QuantLib::Date>& optionletDates,
				const std::vector<QuantLib::Real>& strikes, const QuantLib::Matrix& vols,
				const std::string& volatilityType, QuantLib::Real displacement, bool permanent)
		: YoYOptionletVolatilitySurface(properties, permanent) {
				QL_REQUIRE(vols.rows() == optionletDates.size() && vols.columns() == strikes.size(),
						"vols matrix must be optionlet dates x strikes");
				libraryObject_ = ExtPtr(new QuantExt::StrippedYoYInflationOptionletVol(settlementDays, calendar, bdc,
						dayCounter, observationLag, frequency, false, optionletDates, strikes, toQuotes(vols),
						toVolType(volatilityType), displacement));
		}

		std::vector<QuantLib::Real> qleZeroInflationTSZeroRate(const QleZeroInflHandle& curve,
				const std::vector<QuantLib::Date>& dates, bool extrapolate) {
				QL_REQUIRE(!curve.empty(), "empty curve");
				std::vector<QuantLib::Real> r;
				for (const auto& d : dates)
						r.push_back(curve->zeroRate(d, extrapolate));
				return r;
		}

		std::vector<QuantLib::Real> qleYoYInflationTSYoYRate(const QleYoYInflHandle& curve,
				const std::vector<QuantLib::Date>& dates, bool extrapolate) {
				QL_REQUIRE(!curve.empty(), "empty curve");
				std::vector<QuantLib::Real> r;
				for (const auto& d : dates)
						r.push_back(curve->yoyRate(d, extrapolate));
				return r;
		}

		std::vector<QuantLib::Real> qleCPIVolatility(const QleCPIVolHandle& vol,
				const std::vector<QuantLib::Date>& dates, QuantLib::Real strike, bool extrapolate) {
				QL_REQUIRE(!vol.empty(), "empty vol");
				std::vector<QuantLib::Real> r;
				for (const auto& d : dates)
						r.push_back(vol->volatility(d, strike, QuantLib::Period(-1, QuantLib::Days), extrapolate));
				return r;
		}

		std::vector<QuantLib::Real> qleYoYOptionletVolatility(const QleYoYVolHandle& vol,
				const std::vector<QuantLib::Date>& dates, QuantLib::Real strike, bool extrapolate) {
				QL_REQUIRE(!vol.empty(), "empty vol");
				std::vector<QuantLib::Real> r;
				for (const auto& d : dates)
						r.push_back(vol->volatility(d, strike, QuantLib::Period(-1, QuantLib::Days), extrapolate));
				return r;
		}

		namespace {
				typedef QuantExt::CPIPriceVolatilitySurface<QuantLib::Linear, QuantLib::Linear> QleCPIPriceVolSurf;
				shared_ptr<QleCPIPriceVolSurf> qleCPIPriceSurf(const QleCPIVolHandle& h) {
						shared_ptr<QleCPIPriceVolSurf> s = boost::dynamic_pointer_cast<QleCPIPriceVolSurf>(h.currentLink());
						QL_REQUIRE(s, "object is not a CPIPriceVolatilitySurface (use qleCPIPriceVolatilitySurface)");
						return s;
				}
				shared_ptr<QuantExt::InterpolatedCPIInflationCurve<QuantLib::Linear> > qleCPICurve(const QleZeroInflHandle& h) {
						shared_ptr<QuantExt::InterpolatedCPIInflationCurve<QuantLib::Linear> > c =
								boost::dynamic_pointer_cast<QuantExt::InterpolatedCPIInflationCurve<QuantLib::Linear> >(h.currentLink());
						QL_REQUIRE(c, "object is not an InterpolatedCPIInflationCurve (use qleInterpolatedCPIInflationCurve)");
						return c;
				}
		}

		std::vector<QuantLib::Real> qleCPIPriceVolatilitySurfaceStrikes(const QleCPIVolHandle& surface) {
				return qleCPIPriceSurf(surface)->strikes();
		}

		QuantLib::Matrix qleCPIPriceVolatilitySurfaceVolData(const QleCPIVolHandle& surface) {
				return qleCPIPriceSurf(surface)->volData();
		}

		std::vector<QuantLib::Date> qleInterpolatedCPIInflationCurveDates(const QleZeroInflHandle& curve) {
				return qleCPICurve(curve)->dates();
		}

		std::vector<QuantLib::Real> qleInterpolatedCPIInflationCurveData(const QleZeroInflHandle& curve) {
				return qleCPICurve(curve)->data();
		}

}
