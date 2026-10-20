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

#include <qlo/qle/volatilities.hpp>

#include <ql/math/interpolations/linearinterpolation.hpp>
#include <ql/math/interpolations/loginterpolation.hpp>
#include <ql/math/interpolations/backwardflatinterpolation.hpp>
#include <qle/termstructures/adjusteddefaultcurve.hpp>
#include <qle/termstructures/hazardspreadeddefaulttermstructure.hpp>
#include <qle/termstructures/implieddefaulttermstructure.hpp>
#include <qle/termstructures/terminterpolateddefaultcurve.hpp>
#include <qle/termstructures/interpolatedhazardratecurve.hpp>
#include <qle/termstructures/survivalprobabilitycurve.hpp>
#include <qle/termstructures/survivalprobabilitycurvefromyield.hpp>
#include <qle/termstructures/spreadedsurvivalprobabilitytermstructure.hpp>
#include <qle/termstructures/multisectiondefaultcurve.hpp>
#include <qle/termstructures/generatordefaulttermstructure.hpp>
#include <qle/termstructures/blackinvertedvoltermstructure.hpp>
#include <qle/termstructures/blackmonotonevarvoltermstructure.hpp>
#include <qle/termstructures/blackvolconstantspread.hpp>
#include <qle/termstructures/blackvariancecurve3.hpp>
#include <qle/termstructures/blackvariancesurfacemoneyness.hpp>
#include <qle/termstructures/blackvariancesurfacesparse.hpp>
#include <qle/termstructures/fxblackvolsurface.hpp>
#include <qle/termstructures/spreadedblackvolatilitycurve.hpp>
#include <qle/termstructures/blackvolsurfacewithatm.hpp>
#include <qle/termstructures/spreadedoptionletvolatility.hpp>
#include <qle/termstructures/optionletcurve.hpp>
#include <qle/termstructures/proxyoptionletvolatility.hpp>
#include <qle/termstructures/swaptionvolconstantspread.hpp>
#include <qle/termstructures/atmadjustedsmilesection.hpp>
#include <qle/termstructures/spreadedsmilesection.hpp>
#include <qle/termstructures/blacktriangulationatmvol.hpp>
#include <qle/termstructures/capfloortermvolsurface.hpp>
#include <qle/termstructures/optionletstripper1.hpp>
#include <qle/termstructures/strippedoptionletadapter.hpp>
#include <qle/math/flatextrapolation.hpp>
#include <ql/math/interpolations/cubicinterpolation.hpp>

using ObjectHandler::ValueObject;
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
		}

		QleAdjustedDefaultCurve::QleAdjustedDefaultCurve(const QleProps& properties, const QleDptsHandle& source,
				const QleQuoteHandle& multiplier, bool permanent)
		: DefaultProbabilityTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::AdjustedDefaultCurve(source, multiplier));
		}

		QleHazardSpreadedDefaultCurve::QleHazardSpreadedDefaultCurve(const QleProps& properties,
				const QleDptsHandle& source, const QleQuoteHandle& spread, bool permanent)
		: DefaultProbabilityTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::HazardSpreadedDefaultTermStructure(source, spread));
		}

		QleImpliedDefaultCurve::QleImpliedDefaultCurve(const QleProps& properties, const QleDptsHandle& source,
				const QuantLib::Date& referenceDate, bool permanent)
		: DefaultProbabilityTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::ImpliedDefaultTermStructure(source, referenceDate));
		}

		QleTermInterpolatedDefaultCurve::QleTermInterpolatedDefaultCurve(const QleProps& properties,
				const QleDptsHandle& curve1, const QleDptsHandle& curve2, QuantLib::Real alpha, bool permanent)
		: DefaultProbabilityTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::TermInterpolatedDefaultCurve(curve1, curve2, alpha));
		}

		QleInterpolatedHazardRateCurve::QleInterpolatedHazardRateCurve(const QleProps& properties,
				const std::vector<QuantLib::Date>& dates, const std::vector<QuantLib::Real>& hazardRates,
				const QuantLib::DayCounter& dayCounter, const QuantLib::Calendar& calendar,
				const std::string& interpolation, bool allowNegativeRates, bool permanent)
		: DefaultProbabilityTermStructure(properties, permanent) {
				if (interpolation == "BackwardFlat")
						libraryObject_ = ExtPtr(new QuantExt::InterpolatedHazardRateCurve<QuantLib::BackwardFlat>(
								dates, hazardRates, dayCounter, calendar, QuantLib::BackwardFlat(), allowNegativeRates));
				else if (interpolation == "Linear")
						libraryObject_ = ExtPtr(new QuantExt::InterpolatedHazardRateCurve<QuantLib::Linear>(
								dates, hazardRates, dayCounter, calendar, QuantLib::Linear(), allowNegativeRates));
				else
						QL_FAIL("unknown interpolation '" << interpolation << "' (BackwardFlat, Linear)");
		}

		QleSurvivalProbabilityCurve::QleSurvivalProbabilityCurve(const QleProps& properties,
				const std::vector<QuantLib::Date>& dates, const std::vector<QleQuoteHandle>& quotes,
				const QuantLib::DayCounter& dayCounter, const QuantLib::Calendar& calendar,
				const std::string& interpolation, const std::string& extrapolation, bool permanent)
		: DefaultProbabilityTermStructure(properties, permanent) {
				QL_REQUIRE(extrapolation == "FlatFwd" || extrapolation == "FlatZero",
									 "unknown extrapolation '" << extrapolation << "' (FlatFwd, FlatZero)");
				bool ff = extrapolation == "FlatFwd";
				std::vector<QleQuoteHandle> noJumps;
				std::vector<QuantLib::Date> noJumpDates;
				if (interpolation == "LogLinear") {
						typedef QuantExt::SurvivalProbabilityCurve<QuantLib::LogLinear> C;
						libraryObject_ = ExtPtr(new C(dates, quotes, dayCounter, calendar, noJumps, noJumpDates,
								QuantLib::LogLinear(), ff ? C::Extrapolation::flatFwd : C::Extrapolation::flatZero));
				} else if (interpolation == "Linear") {
						typedef QuantExt::SurvivalProbabilityCurve<QuantLib::Linear> C;
						libraryObject_ = ExtPtr(new C(dates, quotes, dayCounter, calendar, noJumps, noJumpDates,
								QuantLib::Linear(), ff ? C::Extrapolation::flatFwd : C::Extrapolation::flatZero));
				} else
						QL_FAIL("unknown interpolation '" << interpolation << "' (LogLinear, Linear)");
		}

		QleSurvivalProbabilityCurveFromYield::QleSurvivalProbabilityCurveFromYield(const QleProps& properties,
				const QleYtsHandle& yieldCurve, const QleQuoteHandle& recoveryRate, bool permanent)
		: DefaultProbabilityTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::SurvivalProbabilityCurveFromYield(yieldCurve, recoveryRate));
		}

		QleSpreadedSurvivalProbabilityCurve::QleSpreadedSurvivalProbabilityCurve(const QleProps& properties,
				const QleDptsHandle& referenceCurve, const std::vector<QuantLib::Date>& dates,
				const std::vector<QleQuoteHandle>& spreads, const std::string& extrapolation, bool permanent)
		: DefaultProbabilityTermStructure(properties, permanent) {
				typedef QuantExt::SpreadedSurvivalProbabilityTermStructure C;
				QL_REQUIRE(extrapolation == "FlatFwd" || extrapolation == "FlatZero",
									 "unknown extrapolation '" << extrapolation << "' (FlatFwd, FlatZero)");
				libraryObject_ = ExtPtr(new C(referenceCurve,
						toTimes(dates, referenceCurve->dayCounter(), referenceCurve->referenceDate()), spreads,
						extrapolation == "FlatFwd" ? C::Extrapolation::flatFwd : C::Extrapolation::flatZero));
		}

		QleMultiSectionDefaultCurve::QleMultiSectionDefaultCurve(const QleProps& properties,
				const std::vector<QleDptsHandle>& sourceCurves, const std::vector<QleQuoteHandle>& recoveryRates,
				const std::vector<QuantLib::Date>& switchDates, const QleQuoteHandle& recoveryRate,
				const QuantLib::DayCounter& dayCounter, bool extrapolate, bool permanent)
		: DefaultProbabilityTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::MultiSectionDefaultCurve(sourceCurves, recoveryRates,
						switchDates, recoveryRate, dayCounter, extrapolate));
		}

		QleGeneratorDefaultCurve::QleGeneratorDefaultCurve(const QleProps& properties, const std::string& matrixType,
				const QuantLib::Matrix& matrix, QuantLib::Size initialState, const QuantLib::Date& referenceDate,
				const QuantLib::DayCounter& dayCounter, bool permanent)
		: DefaultProbabilityTermStructure(properties, permanent) {
				typedef QuantExt::GeneratorDefaultProbabilityTermStructure C;
				C::MatrixType t;
				if (matrixType == "Transition") t = C::MatrixType::Transition;
				else if (matrixType == "Generator") t = C::MatrixType::Generator;
				else QL_FAIL("unknown matrix type '" << matrixType << "' (Transition, Generator)");
				libraryObject_ = ExtPtr(new C(t, matrix, initialState, referenceDate, QuantLib::NullCalendar(), dayCounter));
		}

		QleBlackInvertedVol::QleBlackInvertedVol(const QleProps& properties, const QleBlackVolHandle& vol,
				bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackInvertedVolTermStructure(vol));
		}

		QleBlackMonotoneVarVol::QleBlackMonotoneVarVol(const QleProps& properties, const QleBlackVolHandle& vol,
				const std::vector<QuantLib::Time>& timePoints, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackMonotoneVarVolTermStructure(vol, timePoints));
		}

		QleBlackVolConstantSpread::QleBlackVolConstantSpread(const QleProps& properties, const QleBlackVolHandle& atm,
				const QleBlackVolHandle& surface, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackVolatilityConstantSpread(atm, surface));
		}

		QleBlackVarianceCurve3::QleBlackVarianceCurve3(const QleProps& properties, QuantLib::Natural settlementDays,
				const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention bdc,
				const QuantLib::DayCounter& dayCounter, const std::vector<QuantLib::Time>& times,
				const std::vector<QleQuoteHandle>& vols, bool requireMonotoneVariance, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackVarianceCurve3(settlementDays, calendar, bdc, dayCounter,
						times, vols, requireMonotoneVariance));
		}

		QleBlackVarianceSurfaceMoneynessSpot::QleBlackVarianceSurfaceMoneynessSpot(const QleProps& properties,
				const QuantLib::Date& referenceDate, const QuantLib::Calendar& calendar, const QleQuoteHandle& spot,
				const std::vector<QuantLib::Time>& times, const std::vector<QuantLib::Real>& moneyness,
				const std::vector<std::vector<QleQuoteHandle> >& vols, const QuantLib::DayCounter& dayCounter,
				bool stickyStrike, bool flatExtrapMoneyness, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackVarianceSurfaceMoneynessSpot(referenceDate, calendar, spot,
						times, moneyness, vols, dayCounter, stickyStrike, flatExtrapMoneyness));
		}

		QleBlackVarianceSurfaceMoneynessSpotFloating::QleBlackVarianceSurfaceMoneynessSpotFloating(const QleProps& properties,
				const QuantLib::Calendar& calendar, const QleQuoteHandle& spot,
				const std::vector<QuantLib::Time>& times, const std::vector<QuantLib::Real>& moneyness,
				const std::vector<std::vector<QleQuoteHandle> >& vols, const QuantLib::DayCounter& dayCounter,
				bool stickyStrike, bool flatExtrapMoneyness, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackVarianceSurfaceMoneynessSpot(calendar, spot,
						times, moneyness, vols, dayCounter, stickyStrike, flatExtrapMoneyness));
		}

		QleBlackVarianceSurfaceMoneynessForward::QleBlackVarianceSurfaceMoneynessForward(const QleProps& properties,
				const QuantLib::Date& referenceDate, const QuantLib::Calendar& calendar, const QleQuoteHandle& spot,
				const std::vector<QuantLib::Time>& times, const std::vector<QuantLib::Real>& moneyness,
				const std::vector<std::vector<QleQuoteHandle> >& vols, const QuantLib::DayCounter& dayCounter,
				const QleYtsHandle& forTS, const QleYtsHandle& domTS,
				bool stickyStrike, bool flatExtrapMoneyness, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackVarianceSurfaceMoneynessForward(referenceDate, calendar, spot,
						times, moneyness, vols, dayCounter, forTS, domTS, stickyStrike, flatExtrapMoneyness));
		}

		QleBlackVarianceSurfaceMoneynessForwardFloating::QleBlackVarianceSurfaceMoneynessForwardFloating(const QleProps& properties,
				const QuantLib::Calendar& calendar, const QleQuoteHandle& spot,
				const std::vector<QuantLib::Time>& times, const std::vector<QuantLib::Real>& moneyness,
				const std::vector<std::vector<QleQuoteHandle> >& vols, const QuantLib::DayCounter& dayCounter,
				const QleYtsHandle& forTS, const QleYtsHandle& domTS,
				bool stickyStrike, bool flatExtrapMoneyness, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackVarianceSurfaceMoneynessForward(calendar, spot,
						times, moneyness, vols, dayCounter, forTS, domTS, stickyStrike, flatExtrapMoneyness));
		}

		QleBlackVarianceSurfaceSparse::QleBlackVarianceSurfaceSparse(const QleProps& properties,
				const QuantLib::Date& referenceDate, const QuantLib::Calendar& calendar,
				const std::vector<QuantLib::Date>& dates, const std::vector<QuantLib::Real>& strikes,
				const std::vector<QuantLib::Real>& vols, const QuantLib::DayCounter& dayCounter, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackVarianceSurfaceSparse(referenceDate, calendar, dates,
						strikes, vols, dayCounter));
		}

		QleFxBlackVannaVolgaSurface::QleFxBlackVannaVolgaSurface(const QleProps& properties,
				const QuantLib::Date& referenceDate, const std::vector<QuantLib::Date>& dates,
				const std::vector<QuantLib::Real>& atmVols, const std::vector<QuantLib::Real>& rr,
				const std::vector<QuantLib::Real>& bf, const QuantLib::DayCounter& dayCounter,
				const QuantLib::Calendar& calendar, const QleQuoteHandle& fxSpot, const QleYtsHandle& domesticTS,
				const QleYtsHandle& foreignTS, bool firstApprox, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::FxBlackVannaVolgaVolatilitySurface(referenceDate, dates, atmVols,
						rr, bf, dayCounter, calendar, fxSpot, domesticTS, foreignTS, true, firstApprox));
		}

		QleSpreadedBlackVolatilityCurve::QleSpreadedBlackVolatilityCurve(const QleProps& properties,
				const QleBlackVolHandle& referenceVol, const std::vector<QuantLib::Time>& times,
				const std::vector<QleQuoteHandle>& volSpreads, bool useAtmReferenceVolsOnly, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::SpreadedBlackVolatilityCurve(referenceVol, times, volSpreads,
						useAtmReferenceVolsOnly));
		}

		QleBlackVolatilityWithATM::QleBlackVolatilityWithATM(const QleProps& properties,
				const QleBlackVolHandle& surface, const QleQuoteHandle& spot, const QleYtsHandle& yield1,
				const QleYtsHandle& yield2, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackVolatilityWithATM(surface.currentLink(), spot, yield1, yield2));
		}

		QleSpreadedOptionletVolatility::QleSpreadedOptionletVolatility(const QleProps& properties,
				const QleOptionletVolHandle& baseVol, const QleQuoteHandle& spread, bool permanent)
		: OptionletVolatilityStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::SpreadedOptionletVolatility(baseVol, spread));
		}

		QleOptionletCurve::QleOptionletCurve(const QleProps& properties, const std::vector<QuantLib::Date>& dates,
				const std::vector<QuantLib::Real>& vols, QuantLib::BusinessDayConvention bdc,
				const QuantLib::DayCounter& dayCounter, const QuantLib::Calendar& calendar,
				const std::string& volatilityType, QuantLib::Real displacement, bool flatFirstPeriod, bool permanent)
		: OptionletVolatilityStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::OptionletCurve(dates, vols, bdc, dayCounter, calendar,
						toVolType(volatilityType), displacement, flatFirstPeriod));
		}

		QleProxyOptionletVolatility::QleProxyOptionletVolatility(const QleProps& properties,
				const QleOptionletVolHandle& baseVol, const shared_ptr<QuantLib::IborIndex>& baseIndex,
				const shared_ptr<QuantLib::IborIndex>& targetIndex, QuantLib::Real scalingFactor, bool permanent)
		: OptionletVolatilityStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::ProxyOptionletVolatility(baseVol, baseIndex, targetIndex,
						0 * QuantLib::Days, 0 * QuantLib::Days, scalingFactor));
		}

		QleSwaptionVolatilityConstantSpread::QleSwaptionVolatilityConstantSpread(const QleProps& properties,
				const QleSwaptionVolHandle& atm, const QleSwaptionVolHandle& cube, bool permanent)
		: SwaptionVolatilityStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::SwaptionVolatilityConstantSpread(atm, cube));
		}

		QleAtmAdjustedSmileSection::QleAtmAdjustedSmileSection(const QleProps& properties, const boost::shared_ptr<QuantLib::SmileSection>& base,
				QuantLib::Real baseAtmLevel, QuantLib::Real targetAtmLevel, bool permanent)
		: SmileSection(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::SmileSection>(new QuantExt::AtmAdjustedSmileSection(base, baseAtmLevel, targetAtmLevel));
		}

		QleSpreadedSmileSection::QleSpreadedSmileSection(const QleProps& properties, const boost::shared_ptr<QuantLib::SmileSection>& base,
				const QleQuoteHandle& spread, bool permanent)
		: SmileSection(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::SmileSection>(new QuantExt::SpreadedSmileSection(base, spread));
		}

		QleBlackTriangulationATMVol::QleBlackTriangulationATMVol(const QleProps& properties, const QleBlackVolHandle& vol1,
				const QleBlackVolHandle& vol2, const QuantLib::Handle<QuantExt::CorrelationTermStructure>& rho, bool staticVol2, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(new QuantExt::BlackTriangulationATMVolTermStructure(vol1, vol2, rho, staticVol2));
		}

		QleCapFloorTermVolSurfaceExact::QleCapFloorTermVolSurfaceExact(const QleProps& properties,
				QuantLib::Natural settlementDays, const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention bdc,
				const std::vector<QuantLib::Period>& optionTenors, const std::vector<QuantLib::Rate>& strikes,
				const std::vector<std::vector<QleQuoteHandle> >& vols, const QuantLib::DayCounter& dc,
				const std::string& interpolation, bool permanent)
		: CapFloorTermVolatilityStructure(properties, permanent) {
				QuantExt::CapFloorTermVolSurfaceExact::InterpolationMethod m;
				if (interpolation == "BicubicSpline") m = QuantExt::CapFloorTermVolSurfaceExact::BicubicSpline;
				else if (interpolation == "Bilinear") m = QuantExt::CapFloorTermVolSurfaceExact::Bilinear;
				else QL_FAIL("unknown interpolation '" << interpolation << "' (BicubicSpline, Bilinear)");
				libraryObject_ = ExtPtr(new QuantExt::CapFloorTermVolSurfaceExact(settlementDays, calendar, bdc,
						optionTenors, strikes, vols, dc, m));
		}

		QleOptionletStripper1::QleOptionletStripper1(const QleProps& properties,
				const shared_ptr<QuantLib::CapFloorTermVolatilityStructure>& surface,
				const shared_ptr<QuantLib::IborIndex>& index, QuantLib::Rate switchStrike,
				QuantLib::Real accuracy, QuantLib::Natural maxIterations, const QleYtsHandle& discount,
				const std::string& volatilityType, QuantLib::Real displacement, bool permanent)
		: OptionletStripper(properties, permanent) {
				shared_ptr<QuantExt::CapFloorTermVolSurface> s =
						boost::dynamic_pointer_cast<QuantExt::CapFloorTermVolSurface>(surface);
				QL_REQUIRE(s, "surface is not a QuantExt CapFloorTermVolSurface (use qleCapFloorTermVolSurfaceExact)");
				libraryObject_ = shared_ptr<QuantLib::StrippedOptionletBase>(new QuantExt::OptionletStripper1(s, index, switchStrike, accuracy,
						maxIterations, discount, toVolType(volatilityType), displacement));
		}

		namespace {
				template <class TI>
				QuantLib::OptionletVolatilityStructure* qleMakeAdapter(
						const shared_ptr<QuantLib::StrippedOptionletBase>& s, const std::string& si) {
						if (si == "Linear")
								return new QuantExt::StrippedOptionletAdapter<TI, QuantLib::Linear>(s);
						if (si == "LinearFlat")
								return new QuantExt::StrippedOptionletAdapter<TI, QuantExt::LinearFlat>(s);
						if (si == "CubicFlat")
								return new QuantExt::StrippedOptionletAdapter<TI, QuantExt::CubicFlat>(s);
						QL_FAIL("unknown smile interpolation '" << si << "' (Linear, LinearFlat, CubicFlat)");
				}
		}

		QleStrippedOptionletAdapter::QleStrippedOptionletAdapter(const QleProps& properties,
				const shared_ptr<QuantLib::StrippedOptionletBase>& stripper,
				const std::string& timeInterpolation, const std::string& smileInterpolation, bool permanent)
		: OptionletVolatilityStructure(properties, permanent) {
				QuantLib::OptionletVolatilityStructure* p = 0;
				if (timeInterpolation == "Linear")
						p = qleMakeAdapter<QuantLib::Linear>(stripper, smileInterpolation);
				else if (timeInterpolation == "LinearFlat")
						p = qleMakeAdapter<QuantExt::LinearFlat>(stripper, smileInterpolation);
				else
						QL_FAIL("unknown time interpolation '" << timeInterpolation << "' (Linear, LinearFlat)");
				libraryObject_ = ExtPtr(p);
		}

}
