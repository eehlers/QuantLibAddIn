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
#include <qle/termstructures/blackvolsurfaceabsolute.hpp>
#include <qle/termstructures/blackvolsurfacedelta.hpp>
#include <qle/termstructures/blackvolsurfacebfrr.hpp>
#include <qle/termstructures/blackvariancesurfacestddevs.hpp>
#include <qle/termstructures/blackvolsurfaceproxy.hpp>
#include <qle/termstructures/swaptionvolcube2.hpp>
#include <qle/termstructures/spreadedswaptionvolatility.hpp>
#include <qle/termstructures/proxyswaptionvolatility.hpp>
#include <qle/termstructures/optionpricesurface.hpp>
#include <qle/termstructures/eqcommoptionsurfacestripper.hpp>
#include <qle/termstructures/equityforwardcurvestripper.hpp>
#include <qle/termstructures/fxvannavolgasmilesection.hpp>
#include <qle/indexes/eqfxindexbase.hpp>
#include <ql/utilities/dataparsers.hpp>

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

		namespace {
				QuantLib::DeltaVolQuote::DeltaType qleDt(const std::string& s) {
						if (s == "Spot") return QuantLib::DeltaVolQuote::Spot;
						if (s == "Fwd") return QuantLib::DeltaVolQuote::Fwd;
						if (s == "PaSpot") return QuantLib::DeltaVolQuote::PaSpot;
						if (s == "PaFwd") return QuantLib::DeltaVolQuote::PaFwd;
						QL_FAIL("unknown delta type '" << s << "', expected Spot, Fwd, PaSpot or PaFwd");
				}
				QuantLib::DeltaVolQuote::AtmType qleAt(const std::string& s) {
						if (s == "AtmNull") return QuantLib::DeltaVolQuote::AtmNull;
						if (s == "AtmSpot") return QuantLib::DeltaVolQuote::AtmSpot;
						if (s == "AtmFwd") return QuantLib::DeltaVolQuote::AtmFwd;
						if (s == "AtmDeltaNeutral") return QuantLib::DeltaVolQuote::AtmDeltaNeutral;
						if (s == "AtmVegaMax") return QuantLib::DeltaVolQuote::AtmVegaMax;
						if (s == "AtmGammaMax") return QuantLib::DeltaVolQuote::AtmGammaMax;
						if (s == "AtmPutCall50") return QuantLib::DeltaVolQuote::AtmPutCall50;
						QL_FAIL("unknown ATM type '" << s << "'");
				}
				QuantLib::Matrix qleMatrix(const std::vector<std::vector<QuantLib::Real> >& m) {
						QL_REQUIRE(!m.empty(), "empty matrix");
						QuantLib::Matrix r(m.size(), m[0].size());
						for (QuantLib::Size i = 0; i < m.size(); ++i) {
								QL_REQUIRE(m[i].size() == m[0].size(), "ragged matrix input");
								for (QuantLib::Size j = 0; j < m[i].size(); ++j)
										r[i][j] = m[i][j];
						}
						return r;
				}
				QuantLib::Exercise::Type qleExType(const std::string& s) {
						if (s == "European") return QuantLib::Exercise::European;
						if (s == "American") return QuantLib::Exercise::American;
						QL_FAIL("unknown exercise type '" << s << "' (European, American)");
				}
				template <class T>
				shared_ptr<T> qleVCast(const shared_ptr<QuantLib::Index>& p, const char* what) {
						shared_ptr<T> r = boost::dynamic_pointer_cast<T>(p);
						QL_REQUIRE(r, "index is not a " << what);
						return r;
				}
				shared_ptr<QuantExt::OptionPriceSurface> qlePriceSurface(const shared_ptr<QuantLib::TermStructure>& p) {
						shared_ptr<QuantExt::OptionPriceSurface> r = boost::dynamic_pointer_cast<QuantExt::OptionPriceSurface>(p);
						QL_REQUIRE(r, "object is not an OptionPriceSurface (use qleOptionPriceSurface)");
						return r;
				}
		}

		QleBlackVolatilitySurfaceAbsolute::QleBlackVolatilitySurfaceAbsolute(const QleProps& properties,
				const QuantLib::Date& referenceDate, const std::vector<QuantLib::Date>& dates,
				const std::vector<std::vector<QuantLib::Real> >& strikes, const std::vector<std::vector<QuantLib::Real> >& vols,
				const QuantLib::DayCounter& dayCounter, const QuantLib::Calendar& calendar, const QleQuoteHandle& spot,
				QuantLib::Natural spotDays, const QuantLib::Calendar& spotCalendar, const QleYtsHandle& domTS,
				const QleYtsHandle& forTS, const std::string& deltaType, const std::string& atmType,
				const std::string& switchTenor, const std::string& longTermDeltaType, const std::string& longTermAtmType,
				const std::string& smileInterpolation, bool flatExtrapolation, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				QuantExt::BlackVolatilitySurfaceAbsolute::SmileInterpolation si;
				if (smileInterpolation == "Linear") si = QuantExt::BlackVolatilitySurfaceAbsolute::SmileInterpolation::Linear;
				else if (smileInterpolation == "Cubic") si = QuantExt::BlackVolatilitySurfaceAbsolute::SmileInterpolation::Cubic;
				else QL_FAIL("unknown smile interpolation '" << smileInterpolation << "' (Linear, Cubic)");
				libraryObject_ = ExtPtr(new QuantExt::BlackVolatilitySurfaceAbsolute(referenceDate, dates, strikes, vols,
						dayCounter, calendar, spot, spotDays, spotCalendar, domTS, forTS, qleDt(deltaType), qleAt(atmType),
						QuantLib::PeriodParser::parse(switchTenor), qleDt(longTermDeltaType), qleAt(longTermAtmType), si,
						flatExtrapolation));
		}

		QleBlackVolatilitySurfaceDelta::QleBlackVolatilitySurfaceDelta(const QleProps& properties,
				const QuantLib::Date& referenceDate, const std::vector<QuantLib::Date>& dates,
				const std::vector<QuantLib::Real>& putDeltas, const std::vector<QuantLib::Real>& callDeltas, bool hasAtm,
				const std::vector<std::vector<QuantLib::Real> >& vols, const QuantLib::DayCounter& dayCounter,
				const QuantLib::Calendar& calendar, const QleQuoteHandle& spot, const QleYtsHandle& domTS,
				const QleYtsHandle& forTS, const std::string& deltaType, const std::string& atmType,
				const std::string& switchTenor, const std::string& longTermDeltaType, const std::string& longTermAtmType,
				const std::string& interpolation, bool flatStrikeExtrapolation, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				typedef QuantExt::InterpolatedSmileSection::InterpolationMethod IM;
				IM im;
				if (interpolation == "Linear") im = IM::Linear;
				else if (interpolation == "NaturalCubic") im = IM::NaturalCubic;
				else if (interpolation == "FinancialCubic") im = IM::FinancialCubic;
				else if (interpolation == "CubicSpline") im = IM::CubicSpline;
				else QL_FAIL("unknown interpolation '" << interpolation << "' (Linear, NaturalCubic, FinancialCubic, CubicSpline)");
				libraryObject_ = ExtPtr(new QuantExt::BlackVolatilitySurfaceDelta(referenceDate, dates, putDeltas, callDeltas,
						hasAtm, qleMatrix(vols), dayCounter, calendar, spot, domTS, forTS, qleDt(deltaType), qleAt(atmType),
						QuantLib::ext::nullopt, QuantLib::PeriodParser::parse(switchTenor), qleDt(longTermDeltaType),
						qleAt(longTermAtmType), QuantLib::ext::nullopt, im, flatStrikeExtrapolation));
		}

		QleBlackVolatilitySurfaceBFRR::QleBlackVolatilitySurfaceBFRR(const QleProps& properties,
				const QuantLib::Date& referenceDate, const std::vector<QuantLib::Date>& dates,
				const std::vector<QuantLib::Real>& deltas, const std::vector<std::vector<QuantLib::Real> >& bfQuotes,
				const std::vector<std::vector<QuantLib::Real> >& rrQuotes, const std::vector<QuantLib::Real>& atmQuotes,
				const QuantLib::DayCounter& dayCounter, const QuantLib::Calendar& calendar, const QleQuoteHandle& spot,
				QuantLib::Natural spotDays, const QuantLib::Calendar& spotCalendar, const QleYtsHandle& domTS,
				const QleYtsHandle& forTS, const std::string& deltaType, const std::string& atmType,
				const std::string& switchTenor, const std::string& longTermDeltaType, const std::string& longTermAtmType,
				const std::string& rrInFavorOf, bool butterflyIsBrokerStyle, const std::string& smileInterpolation,
				bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				QuantExt::BlackVolatilitySurfaceBFRR::SmileInterpolation si;
				if (smileInterpolation == "Linear") si = QuantExt::BlackVolatilitySurfaceBFRR::SmileInterpolation::Linear;
				else if (smileInterpolation == "Cubic") si = QuantExt::BlackVolatilitySurfaceBFRR::SmileInterpolation::Cubic;
				else QL_FAIL("unknown smile interpolation '" << smileInterpolation << "' (Linear, Cubic)");
				QuantLib::Option::Type rr;
				if (rrInFavorOf == "Call") rr = QuantLib::Option::Call;
				else if (rrInFavorOf == "Put") rr = QuantLib::Option::Put;
				else QL_FAIL("unknown risk reversal side '" << rrInFavorOf << "' (Call, Put)");
				libraryObject_ = ExtPtr(new QuantExt::BlackVolatilitySurfaceBFRR(referenceDate, dates, deltas, bfQuotes,
						rrQuotes, atmQuotes, dayCounter, calendar, spot, spotDays, spotCalendar, domTS, forTS,
						qleDt(deltaType), qleAt(atmType), QuantLib::PeriodParser::parse(switchTenor),
						qleDt(longTermDeltaType), qleAt(longTermAtmType), rr, butterflyIsBrokerStyle, si));
		}

		QleBlackVarianceSurfaceStdDevs::QleBlackVarianceSurfaceStdDevs(const QleProps& properties,
				const QuantLib::Calendar& calendar, const QleQuoteHandle& spot, const std::vector<QuantLib::Time>& times,
				const std::vector<QuantLib::Real>& stdDevs, const std::vector<std::vector<QleQuoteHandle> >& vols,
				const QuantLib::DayCounter& dayCounter, const shared_ptr<QuantLib::Index>& index, bool stickyStrike,
				bool flatExtrapMoneyness, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackVarianceSurfaceStdDevs(calendar, spot, times, stdDevs, vols,
						dayCounter, qleVCast<QuantExt::EqFxIndexBase>(index, "FxIndex or EquityIndex"), stickyStrike,
						flatExtrapMoneyness));
		}

		QleBlackVolatilitySurfaceProxy::QleBlackVolatilitySurfaceProxy(const QleProps& properties,
				const shared_ptr<QuantLib::BlackVolTermStructure>& proxySurface, const shared_ptr<QuantLib::Index>& index,
				const shared_ptr<QuantLib::Index>& proxyIndex, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackVolatilitySurfaceProxy(proxySurface,
						qleVCast<QuantExt::EqFxIndexBase>(index, "FxIndex or EquityIndex"),
						qleVCast<QuantExt::EqFxIndexBase>(proxyIndex, "FxIndex or EquityIndex")));
		}

		QleSwaptionVolCube2::QleSwaptionVolCube2(const QleProps& properties, const QleSwaptionVolHandle& atmVol,
				const std::vector<QuantLib::Period>& optionTenors, const std::vector<QuantLib::Period>& swapTenors,
				const std::vector<QuantLib::Spread>& strikeSpreads, const std::vector<std::vector<QleQuoteHandle> >& volSpreads,
				const shared_ptr<QuantLib::SwapIndex>& swapIndexBase, const shared_ptr<QuantLib::SwapIndex>& shortSwapIndexBase,
				bool vegaWeightedSmileFit, bool flatExtrapolation, bool volsAreSpreads, bool permanent)
		: SwaptionVolatilityCube(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::SwaptionVolCube2(atmVol, optionTenors, swapTenors, strikeSpreads,
						volSpreads, swapIndexBase, shortSwapIndexBase, vegaWeightedSmileFit, flatExtrapolation, volsAreSpreads));
		}

		QleSpreadedSwaptionVolatility::QleSpreadedSwaptionVolatility(const QleProps& properties,
				const QleSwaptionVolHandle& base, const std::vector<QuantLib::Period>& optionTenors,
				const std::vector<QuantLib::Period>& swapTenors, const std::vector<QuantLib::Real>& strikeSpreads,
				const std::vector<std::vector<QleQuoteHandle> >& volSpreads, const shared_ptr<QuantLib::SwapIndex>& swapIndexBase,
				const shared_ptr<QuantLib::SwapIndex>& shortSwapIndexBase, bool stickyAbsMoney, bool permanent)
		: SwaptionVolatilityStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::SpreadedSwaptionVolatility(base, optionTenors, swapTenors,
						strikeSpreads, volSpreads, swapIndexBase, shortSwapIndexBase, swapIndexBase, shortSwapIndexBase,
						stickyAbsMoney));
		}

		QleProxySwaptionVolatility::QleProxySwaptionVolatility(const QleProps& properties, const QleSwaptionVolHandle& baseVol,
				const shared_ptr<QuantLib::SwapIndex>& baseSwapIndexBase, const shared_ptr<QuantLib::SwapIndex>& baseShortSwapIndexBase,
				const shared_ptr<QuantLib::SwapIndex>& targetSwapIndexBase,
				const shared_ptr<QuantLib::SwapIndex>& targetShortSwapIndexBase, bool permanent)
		: SwaptionVolatilityStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::ProxySwaptionVolatility(baseVol, baseSwapIndexBase,
						baseShortSwapIndexBase, targetSwapIndexBase, targetShortSwapIndexBase));
		}

		QleOptionPriceSurface::QleOptionPriceSurface(const QleProps& properties, const QuantLib::Date& referenceDate,
				const std::vector<QuantLib::Date>& dates, const std::vector<QuantLib::Real>& strikes,
				const std::vector<QuantLib::Real>& prices, const QuantLib::DayCounter& dayCounter,
				const QuantLib::Calendar& calendar, bool permanent)
		: TermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::OptionPriceSurface(referenceDate, dates, strikes, prices,
						dayCounter, calendar));
		}

		QleEquityOptionSurfaceStripper::QleEquityOptionSurfaceStripper(const QleProps& properties,
				const shared_ptr<QuantExt::EquityIndex2>& equityIndex, const shared_ptr<QuantLib::TermStructure>& callSurface,
				const shared_ptr<QuantLib::TermStructure>& putSurface, const QuantLib::Calendar& calendar,
				const QuantLib::DayCounter& dayCounter, const std::string& exerciseType, bool preferOutOfTheMoney,
				bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				shared_ptr<QuantExt::EquityOptionSurfaceStripper> s(new QuantExt::EquityOptionSurfaceStripper(
						QuantLib::Handle<QuantExt::EquityIndex2>(equityIndex), qlePriceSurface(callSurface),
						qlePriceSurface(putSurface), calendar, dayCounter, qleExType(exerciseType), true, true,
						QuantLib::BlackVolTimeExtrapolation::Type::FlatVolatility, preferOutOfTheMoney));
				libraryObject_ = ExtPtr(s->volSurface());
		}

		QuantLib::Real qleOptionPriceSurfacePrice(const shared_ptr<QuantLib::TermStructure>& surface,
				const QuantLib::Date& date, QuantLib::Real strike) {
				return qlePriceSurface(surface)->price(date, strike);
		}

		std::vector<QuantLib::Real> qleEquityForwardCurveStripperForwards(const shared_ptr<QuantLib::TermStructure>& callSurface,
				const shared_ptr<QuantLib::TermStructure>& putSurface, const QleYtsHandle& forecastCurve,
				const QleQuoteHandle& spot, const std::string& exerciseType) {
				QleYtsHandle fc = forecastCurve;
				QleQuoteHandle sp = spot;
				QuantExt::EquityForwardCurveStripper s(qlePriceSurface(callSurface), qlePriceSurface(putSurface), fc, sp,
						qleExType(exerciseType));
				return s.forwards();
		}

		std::vector<QuantLib::Real> qleVannaVolgaSmileVolatility(QuantLib::Real spot, QuantLib::Real rd, QuantLib::Real rf,
				QuantLib::Time t, QuantLib::Real atmVol, QuantLib::Real rr, QuantLib::Real bf,
				const std::vector<QuantLib::Real>& strikes, bool firstApprox, const std::string& atmType,
				const std::string& deltaType, QuantLib::Real delta) {
				QuantExt::VannaVolgaSmileSection s(spot, rd, rf, t, atmVol, rr, bf, firstApprox, qleAt(atmType),
						qleDt(deltaType), delta);
				std::vector<QuantLib::Real> r;
				for (QuantLib::Real k : strikes)
						r.push_back(s.volatility(k));
				return r;
		}

		std::vector<std::vector<ObjectHandler::property_t> > qleBlackVolatilitySurfaceBFRRSmileStatus(
				const shared_ptr<QuantLib::BlackVolTermStructure>& surface) {
				shared_ptr<QuantExt::BlackVolatilitySurfaceBFRR> s = boost::dynamic_pointer_cast<QuantExt::BlackVolatilitySurfaceBFRR>(surface);
				QL_REQUIRE(s, "object is not a BlackVolatilitySurfaceBFRR (use qleBlackVolatilitySurfaceBFRR)");
				s->blackVol(s->dates().front(), s->spot()->value(), true);
				std::vector<std::vector<ObjectHandler::property_t> > r;
				for (QuantLib::Size i = 0; i < s->dates().size(); ++i) {
						std::string m;
						if (i < s->smileMessages().size())
								for (const std::string& x : s->smileMessages()[i])
										m += (m.empty() ? "" : "; ") + x;
						std::vector<ObjectHandler::property_t> row;
						row.push_back(static_cast<long>(s->dates()[i].serialNumber()));
						row.push_back(i < s->smileHasError().size() ? static_cast<bool>(s->smileHasError()[i]) : false);
						row.push_back(i < s->smileHasWarning().size() ? static_cast<bool>(s->smileHasWarning()[i]) : false);
						row.push_back(m);
						r.push_back(row);
				}
				return r;
		}

		std::vector<QuantLib::Real> qleBlackVolatilitySurfaceBFRRCurrentDeltas(
				const shared_ptr<QuantLib::BlackVolTermStructure>& surface) {
				shared_ptr<QuantExt::BlackVolatilitySurfaceBFRR> s = boost::dynamic_pointer_cast<QuantExt::BlackVolatilitySurfaceBFRR>(surface);
				QL_REQUIRE(s, "object is not a BlackVolatilitySurfaceBFRR (use qleBlackVolatilitySurfaceBFRR)");
				return s->currentDeltas();
		}

		QuantLib::Matrix qleOptionletStripper1Results(const shared_ptr<QuantLib::StrippedOptionletBase>& stripper,
				const std::string& result) {
				shared_ptr<QuantExt::OptionletStripper1> s = boost::dynamic_pointer_cast<QuantExt::OptionletStripper1>(stripper);
				QL_REQUIRE(s, "object is not an OptionletStripper1 (use qleOptionletStripper1)");
				if (result == "CapFloorPrices") return s->capFloorPrices();
				if (result == "CapFloorVolatilities") return s->capFloorVolatilities();
				if (result == "OptionletPrices") return s->optionletPrices();
				QL_FAIL("unknown result '" << result << "' (CapFloorPrices, CapFloorVolatilities, OptionletPrices)");
		}

		std::vector<QuantLib::Date> qleCapFloorTermVolSurfaceExactOptionDates(
				const shared_ptr<QuantLib::CapFloorTermVolatilityStructure>& surface) {
				shared_ptr<QuantExt::CapFloorTermVolSurfaceExact> s = boost::dynamic_pointer_cast<QuantExt::CapFloorTermVolSurfaceExact>(surface);
				QL_REQUIRE(s, "object is not a CapFloorTermVolSurfaceExact (use qleCapFloorTermVolSurfaceExact)");
				return s->optionDates();
		}

		QuantLib::Matrix qleSwaptionVolCube2VolSpreads(const shared_ptr<QuantLib::SwaptionVolatilityStructure>& cube,
				QuantLib::Size strikeIndex) {
				shared_ptr<QuantExt::SwaptionVolCube2> s = boost::dynamic_pointer_cast<QuantExt::SwaptionVolCube2>(cube);
				QL_REQUIRE(s, "object is not a SwaptionVolCube2 (use qleSwaptionVolCube2)");
				s->enableExtrapolation(s->allowsExtrapolation());
				s->volatility(s->optionTenors().front(), s->swapTenors().front(), s->atmStrike(s->optionTenors().front(), s->swapTenors().front()), true);
				return s->volSpreads(strikeIndex);
		}

		namespace {
				QuantExt::CreditVolCurve::Type qleCreditVolType(const std::string& s) {
						if (s == "Spread") return QuantExt::CreditVolCurve::Type::Spread;
						if (s == "Price") return QuantExt::CreditVolCurve::Type::Price;
						QL_FAIL("unknown credit volatility type '" << s << "' (Spread or Price)");
				}
		}

		QleCreditVolCurveWrapper::QleCreditVolCurveWrapper(const QleProps& properties, const QleBlackVolHandle& vol, bool permanent)
		: CreditVolCurve(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::CreditVolCurveWrapper(vol));
		}

		QleInterpolatingCreditVolCurve::QleInterpolatingCreditVolCurve(const QleProps& properties, const QuantLib::Date& referenceDate,
				const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
				const std::vector<QuantLib::Date>& expiries, const std::vector<QuantLib::Period>& terms,
				const std::vector<QuantLib::Real>& strikes, const std::vector<QleQuoteHandle>& vols,
				const std::string& type, bool permanent)
		: CreditVolCurve(properties, permanent) {
				QL_REQUIRE(expiries.size() == terms.size() && expiries.size() == strikes.size() && expiries.size() == vols.size(),
						"expiries (" << expiries.size() << "), terms (" << terms.size() << "), strikes (" << strikes.size()
						<< ") and vols (" << vols.size() << ") must have the same size");
				QuantExt::InterpolatingCreditVolCurve::QuoteMap quotes;
				for (QuantLib::Size i = 0; i < expiries.size(); ++i)
						quotes[std::make_tuple(expiries[i], terms[i], strikes[i])] = vols[i];
				libraryObject_ = ExtPtr(new QuantExt::InterpolatingCreditVolCurve(referenceDate, calendar, bdc, dayCounter,
						std::vector<QuantLib::Period>(), std::vector<QuantLib::Handle<QuantExt::CreditCurve> >(), quotes,
						qleCreditVolType(type)));
		}

		QleSpreadedCreditVolCurve::QleSpreadedCreditVolCurve(const QleProps& properties, const QleCreditVolHandle& baseCurve,
				const std::vector<QuantLib::Date>& expiries, const std::vector<QleQuoteHandle>& spreads,
				bool stickyMoneyness, bool permanent)
		: CreditVolCurve(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::SpreadedCreditVolCurve(baseCurve, expiries, spreads, stickyMoneyness));
		}

		QleProxyCreditVolCurve::QleProxyCreditVolCurve(const QleProps& properties, const QleCreditVolHandle& source, bool permanent)
		: CreditVolCurve(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::ProxyCreditVolCurve(source));
		}

		QleBlackVolFromCreditVolWrapper::QleBlackVolFromCreditVolWrapper(const QleProps& properties, const QleCreditVolHandle& vol,
				QuantLib::Real underlyingLength, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = ExtPtr(new QuantExt::BlackVolFromCreditVolWrapper(vol, underlyingLength));
		}

		QuantLib::Real qleCreditVolCurveVolatility(const QleCreditVolHandle& curve, const QuantLib::Date& expiry,
				QuantLib::Real underlyingLength, QuantLib::Real strike, const std::string& type) {
				QL_REQUIRE(!curve.empty(), "empty credit volatility curve");
				return curve->volatility(expiry, underlyingLength, strike, qleCreditVolType(type));
		}

}
