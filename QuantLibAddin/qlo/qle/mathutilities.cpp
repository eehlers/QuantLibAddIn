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

#if defined(HAVE_CONFIG_H)
		#include <qlo/config.hpp>
#endif

#include <qlo/qle/mathutilities.hpp>

#include <qle/math/blockmatrixinverse.hpp>
#include <qle/math/deltagammavar.hpp>
#include <qle/math/fillemptymatrix.hpp>
#include <qle/math/kendallrankcorrelation.hpp>
#include <qle/math/logquadraticinterpolation.hpp>
#include <qle/math/matrixfunctions.hpp>
#include <qle/math/quadraticinterpolation.hpp>
#include <qle/math/stoplightbounds.hpp>
#include <qle/utilities/barrier.hpp>
#include <qle/utilities/inflation.hpp>
#include <qle/termstructures/blackdeltautilities.hpp>
#include <qle/termstructures/swaptionvolatilityconverter.hpp>
#include <qle/termstructures/immfraratehelper.hpp>

namespace QuantLibAddin {

		QleQuadraticInterpolation::QleQuadraticInterpolation(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
				const std::vector<QuantLib::Real>& x, const std::vector<QuantLib::Handle<QuantLib::Quote> >& yh,
				bool logQuadratic, QuantLib::Real xMul, QuantLib::Real xOffset, QuantLib::Real yMul, QuantLib::Real yOffset,
				QuantLib::Size skip, bool permanent)
		: Interpolation(properties, x, yh, permanent) {
				if (logQuadratic)
						libraryObject_ = boost::shared_ptr<QuantLib::Extrapolator>(new QuantExt::LogQuadraticInterpolation(
								x_.begin(), x_.end(), y_.begin(), xMul, xOffset, yMul, yOffset, skip));
				else
						libraryObject_ = boost::shared_ptr<QuantLib::Extrapolator>(new QuantExt::QuadraticInterpolation(
								x_.begin(), x_.end(), y_.begin(), xMul, xOffset, yMul, yOffset, skip));
				qlInterpolation_ = boost::dynamic_pointer_cast<QuantLib::Interpolation>(libraryObject_);
		}

		QuantLib::Matrix qleMatrixExponential(const QuantLib::Matrix& m) {
				return QuantExt::Expm(m);
		}

		QuantLib::Matrix qleMatrixLogarithm(const QuantLib::Matrix& m) {
				return QuantExt::Logm(m);
		}

		bool qleSupportsMatrixLogarithm() {
				return QuantExt::supports_Logm();
		}

		QuantLib::Matrix qleBlockMatrixInverse(const QuantLib::Matrix& m, const std::vector<QuantLib::Size>& blockIndices) {
				return QuantExt::blockMatrixInverse(m, blockIndices);
		}

		QuantLib::Matrix qleFillIncompleteMatrix(const QuantLib::Matrix& m, bool interpRows, QuantLib::Real blank) {
				QuantLib::Matrix r(m);
				QuantExt::fillIncompleteMatrix(r, interpRows, blank);
				return r;
		}

		QuantLib::Real qleKendallRankCorrelation(const std::vector<QuantLib::Real>& x, const std::vector<QuantLib::Real>& y) {
				QL_REQUIRE(x.size() == y.size(), "x size (" << x.size() << ") does not match y size (" << y.size() << ")");
				return QuantExt::kendallRankCorrelation(x.begin(), x.end(), y.begin());
		}

		QuantLib::Real qleDeltaVar(const QuantLib::Matrix& omega, const std::vector<QuantLib::Real>& delta, QuantLib::Real p) {
				return QuantExt::deltaVar(omega, QuantLib::Array(delta.begin(), delta.end()), p);
		}

		QuantLib::Real qleDeltaGammaVarNormal(const QuantLib::Matrix& omega, const std::vector<QuantLib::Real>& delta,
				const QuantLib::Matrix& gamma, QuantLib::Real p) {
				return QuantExt::deltaGammaVarNormal(omega, QuantLib::Array(delta.begin(), delta.end()), gamma, p);
		}

		QuantLib::Real qleDeltaGammaVarCornishFisher(const QuantLib::Matrix& omega, const std::vector<QuantLib::Real>& delta,
				const QuantLib::Matrix& gamma, QuantLib::Real p) {
				return QuantExt::deltaGammaVarCornishFisher(omega, QuantLib::Array(delta.begin(), delta.end()), gamma, p);
		}

		QuantLib::Real qleDeltaGammaVarSaddlepoint(const QuantLib::Matrix& omega, const std::vector<QuantLib::Real>& delta,
				const QuantLib::Matrix& gamma, QuantLib::Real p) {
				return QuantExt::deltaGammaVarSaddlepoint(omega, QuantLib::Array(delta.begin(), delta.end()), gamma, p);
		}

		std::vector<long> qleStopLightBounds(const std::vector<QuantLib::Real>& stopLightP, QuantLib::Size observations,
				QuantLib::Real p) {
				std::vector<QuantLib::Size> b = QuantExt::stopLightBounds(stopLightP, observations, p);
				return std::vector<long>(b.begin(), b.end());
		}

		std::vector<long> qleStopLightBoundsSimulated(const std::vector<QuantLib::Real>& stopLightP, QuantLib::Size observations,
				QuantLib::Size numberOfDays, QuantLib::Real p, QuantLib::Size numberOfPortfolios, const QuantLib::Matrix& correlation,
				QuantLib::Size samples, QuantLib::Size seed) {
				QuantLib::Matrix c = correlation.empty() ? QuantLib::Matrix(1, 1, 1.0) : correlation;
				std::vector<QuantLib::Size> b =
						QuantExt::stopLightBounds(stopLightP, observations, numberOfDays, p, numberOfPortfolios, c, samples, seed);
				return std::vector<long>(b.begin(), b.end());
		}

		std::vector<QuantLib::Real> qleDecorrelateOverlappingPnls(const std::vector<QuantLib::Real>& pnl, QuantLib::Size numberOfDays) {
				return QuantExt::decorrelateOverlappingPnls(pnl, numberOfDays);
		}

		bool qleCheckBarrier(QuantLib::Real spot, QuantLib::Barrier::Type type, QuantLib::Real barrier, bool strictComparison) {
				return QuantExt::checkBarrier(spot, type, barrier, strictComparison ? 1 : 0);
		}

		QuantLib::Real qleSeasonalizeCPI(const QuantLib::Date& observationDate, QuantLib::Real cpi,
				const QuantLib::Handle<QuantLib::ZeroInflationTermStructure>& ts) {
				return QuantExt::seasonalizeCPI(observationDate, cpi, ts);
		}

		QuantLib::Real qleDeseasonalizeCPI(const QuantLib::Date& observationDate, QuantLib::Real cpi,
				const QuantLib::Handle<QuantLib::ZeroInflationTermStructure>& ts) {
				return QuantExt::deseasonalizeCPI(observationDate, cpi, ts);
		}

		namespace {
				QuantLib::DeltaVolQuote::DeltaType qleDeltaType(const std::string& s) {
						if (s == "Spot") return QuantLib::DeltaVolQuote::Spot;
						if (s == "Fwd") return QuantLib::DeltaVolQuote::Fwd;
						if (s == "PaSpot") return QuantLib::DeltaVolQuote::PaSpot;
						if (s == "PaFwd") return QuantLib::DeltaVolQuote::PaFwd;
						QL_FAIL("unknown delta type '" << s << "', expected Spot, Fwd, PaSpot or PaFwd");
				}
				QuantLib::DeltaVolQuote::AtmType qleAtmType(const std::string& s) {
						if (s == "AtmSpot") return QuantLib::DeltaVolQuote::AtmSpot;
						if (s == "AtmFwd") return QuantLib::DeltaVolQuote::AtmFwd;
						if (s == "AtmDeltaNeutral") return QuantLib::DeltaVolQuote::AtmDeltaNeutral;
						if (s == "AtmVegaMax") return QuantLib::DeltaVolQuote::AtmVegaMax;
						if (s == "AtmGammaMax") return QuantLib::DeltaVolQuote::AtmGammaMax;
						if (s == "AtmPutCall50") return QuantLib::DeltaVolQuote::AtmPutCall50;
						QL_FAIL("unknown ATM type '" << s << "'");
				}
		}

		QuantLib::Real qleGetStrikeFromDelta(QuantLib::Option::Type optionType, QuantLib::Real delta, const std::string& deltaType,
				QuantLib::Real spot, QuantLib::Real domDiscount, QuantLib::Real forDiscount,
				const QuantLib::Handle<QuantLib::BlackVolTermStructure>& vol, QuantLib::Real t, QuantLib::Real accuracy) {
				return QuantExt::getStrikeFromDelta(optionType, delta, qleDeltaType(deltaType), spot, domDiscount, forDiscount,
						vol.currentLink(), t, accuracy);
		}

		QuantLib::Real qleGetAtmStrike(const std::string& deltaType, const std::string& atmType,
				QuantLib::Real spot, QuantLib::Real domDiscount, QuantLib::Real forDiscount,
				const QuantLib::Handle<QuantLib::BlackVolTermStructure>& vol, QuantLib::Real t, QuantLib::Real accuracy, QuantLib::Size maxIterations) {
				return QuantExt::getAtmStrike(qleDeltaType(deltaType), qleAtmType(atmType), spot, domDiscount, forDiscount,
						vol.currentLink(), t, accuracy, maxIterations);
		}

		QuantLib::Real qleConvertSwaptionVolatility(const QuantLib::Date& asof, const QuantLib::Period& optionTenor, const QuantLib::Period& swapTenor,
				const boost::shared_ptr<QuantLib::SwapIndex>& swapIndex, const boost::shared_ptr<QuantLib::SwapIndex>& shortSwapIndex,
				const QuantLib::DayCounter& volDayCounter, QuantLib::Real strikeSpread, QuantLib::Real inputVol, QuantLib::VolatilityType inputType,
				QuantLib::Real inputShift, QuantLib::VolatilityType outputType, QuantLib::Real outputShift) {
				return QuantExt::convertSwaptionVolatility(asof, optionTenor, swapTenor, swapIndex, shortSwapIndex, volDayCounter,
						strikeSpread, inputVol, inputType, inputShift, outputType, outputShift);
		}

		QuantLib::Date qleGetImmDate(const QuantLib::Date& asof, QuantLib::Size i) {
				return QuantExt::getImmDate(asof, i);
		}

}
