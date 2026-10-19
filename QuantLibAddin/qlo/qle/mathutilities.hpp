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

#ifndef qla_qle_mathutilities_hpp
#define qla_qle_mathutilities_hpp

#include <qlo/interpolation.hpp>
#include <ql/handle.hpp>
#include <ql/quote.hpp>
#include <ql/instruments/barriertype.hpp>
#include <ql/math/array.hpp>
#include <ql/math/matrix.hpp>
#include <ql/math/matrixutilities/pseudosqrt.hpp>
#include <ql/time/date.hpp>
#include <ql/termstructures/inflationtermstructure.hpp>
#include <vector>

namespace QuantLibAddin {

		class QleQuadraticInterpolation : public Interpolation {
			public:
				QleQuadraticInterpolation(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const std::vector<QuantLib::Real>& x, const std::vector<QuantLib::Handle<QuantLib::Quote> >& yh,
						bool logQuadratic, QuantLib::Real xMul, QuantLib::Real xOffset, QuantLib::Real yMul,
						QuantLib::Real yOffset, QuantLib::Size skip, bool permanent);
		};

		QuantLib::Matrix qleMatrixExponential(const QuantLib::Matrix& m);
		QuantLib::Matrix qleMatrixLogarithm(const QuantLib::Matrix& m);
		bool qleSupportsMatrixLogarithm();
		QuantLib::Matrix qleBlockMatrixInverse(const QuantLib::Matrix& m, const std::vector<QuantLib::Size>& blockIndices);
		QuantLib::Matrix qleFillIncompleteMatrix(const QuantLib::Matrix& m, bool interpRows, QuantLib::Real blank);
		QuantLib::Real qleKendallRankCorrelation(const std::vector<QuantLib::Real>& x, const std::vector<QuantLib::Real>& y);
		QuantLib::Real qleDeltaVar(const QuantLib::Matrix& omega, const std::vector<QuantLib::Real>& delta, QuantLib::Real p);
		QuantLib::Real qleDeltaGammaVarNormal(const QuantLib::Matrix& omega, const std::vector<QuantLib::Real>& delta,
				const QuantLib::Matrix& gamma, QuantLib::Real p);
		QuantLib::Real qleDeltaGammaVarCornishFisher(const QuantLib::Matrix& omega, const std::vector<QuantLib::Real>& delta,
				const QuantLib::Matrix& gamma, QuantLib::Real p);
		QuantLib::Real qleDeltaGammaVarSaddlepoint(const QuantLib::Matrix& omega, const std::vector<QuantLib::Real>& delta,
				const QuantLib::Matrix& gamma, QuantLib::Real p);
		std::vector<long> qleStopLightBounds(const std::vector<QuantLib::Real>& stopLightP, QuantLib::Size observations,
				QuantLib::Real p);
		std::vector<long> qleStopLightBoundsSimulated(const std::vector<QuantLib::Real>& stopLightP, QuantLib::Size observations,
				QuantLib::Size numberOfDays, QuantLib::Real p, QuantLib::Size numberOfPortfolios, const QuantLib::Matrix& correlation,
				QuantLib::Size samples, QuantLib::Size seed);
		std::vector<QuantLib::Real> qleDecorrelateOverlappingPnls(const std::vector<QuantLib::Real>& pnl, QuantLib::Size numberOfDays);
		bool qleCheckBarrier(QuantLib::Real spot, QuantLib::Barrier::Type type, QuantLib::Real barrier, bool strictComparison);
		QuantLib::Real qleSeasonalizeCPI(const QuantLib::Date& observationDate, QuantLib::Real cpi,
				const QuantLib::Handle<QuantLib::ZeroInflationTermStructure>& ts);
		QuantLib::Real qleDeseasonalizeCPI(const QuantLib::Date& observationDate, QuantLib::Real cpi,
				const QuantLib::Handle<QuantLib::ZeroInflationTermStructure>& ts);

}

#endif
