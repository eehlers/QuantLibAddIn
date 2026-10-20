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

#ifndef qla_qle_volatilities_hpp
#define qla_qle_volatilities_hpp

#include <qlo/termstructures.hpp>
#include <qlo/smilesection.hpp>
#include <qlo/capletvolstructure.hpp>
#include <qle/termstructures/correlationtermstructure.hpp>

#include <ql/handle.hpp>
#include <ql/quote.hpp>
#include <ql/math/matrix.hpp>
#include <ql/time/date.hpp>
#include <ql/time/period.hpp>
#include <ql/time/calendar.hpp>
#include <ql/time/daycounter.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <ql/termstructures/defaulttermstructure.hpp>
#include <ql/termstructures/volatility/equityfx/blackvoltermstructure.hpp>
#include <ql/termstructures/volatility/optionlet/optionletvolatilitystructure.hpp>
#include <ql/termstructures/volatility/swaption/swaptionvolstructure.hpp>
#include <ql/indexes/iborindex.hpp>

#include <string>
#include <vector>

namespace QuantLibAddin {

		typedef QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure> QleDptsHandle;
		typedef QuantLib::Handle<QuantLib::BlackVolTermStructure> QleBlackVolHandle;
		typedef QuantLib::Handle<QuantLib::OptionletVolatilityStructure> QleOptionletVolHandle;
		typedef QuantLib::Handle<QuantLib::SwaptionVolatilityStructure> QleSwaptionVolHandle;
		typedef QuantLib::Handle<QuantLib::YieldTermStructure> QleYtsHandle;
		typedef QuantLib::Handle<QuantLib::Quote> QleQuoteHandle;
		typedef boost::shared_ptr<ObjectHandler::ValueObject> QleProps;

		// credit

		class QleAdjustedDefaultCurve : public DefaultProbabilityTermStructure {
			public:
				QleAdjustedDefaultCurve(const QleProps& properties, const QleDptsHandle& source,
						const QleQuoteHandle& multiplier, bool permanent);
		};

		class QleHazardSpreadedDefaultCurve : public DefaultProbabilityTermStructure {
			public:
				QleHazardSpreadedDefaultCurve(const QleProps& properties, const QleDptsHandle& source,
						const QleQuoteHandle& spread, bool permanent);
		};

		class QleImpliedDefaultCurve : public DefaultProbabilityTermStructure {
			public:
				QleImpliedDefaultCurve(const QleProps& properties, const QleDptsHandle& source,
						const QuantLib::Date& referenceDate, bool permanent);
		};

		class QleTermInterpolatedDefaultCurve : public DefaultProbabilityTermStructure {
			public:
				QleTermInterpolatedDefaultCurve(const QleProps& properties, const QleDptsHandle& curve1,
						const QleDptsHandle& curve2, QuantLib::Real alpha, bool permanent);
		};

		class QleInterpolatedHazardRateCurve : public DefaultProbabilityTermStructure {
			public:
				QleInterpolatedHazardRateCurve(const QleProps& properties, const std::vector<QuantLib::Date>& dates,
						const std::vector<QuantLib::Real>& hazardRates, const QuantLib::DayCounter& dayCounter,
						const QuantLib::Calendar& calendar, const std::string& interpolation,
						bool allowNegativeRates, bool permanent);
		};

		class QleSurvivalProbabilityCurve : public DefaultProbabilityTermStructure {
			public:
				QleSurvivalProbabilityCurve(const QleProps& properties, const std::vector<QuantLib::Date>& dates,
						const std::vector<QleQuoteHandle>& quotes, const QuantLib::DayCounter& dayCounter,
						const QuantLib::Calendar& calendar, const std::string& interpolation,
						const std::string& extrapolation, bool permanent);
		};

		class QleSurvivalProbabilityCurveFromYield : public DefaultProbabilityTermStructure {
			public:
				QleSurvivalProbabilityCurveFromYield(const QleProps& properties, const QleYtsHandle& yieldCurve,
						const QleQuoteHandle& recoveryRate, bool permanent);
		};

		class QleSpreadedSurvivalProbabilityCurve : public DefaultProbabilityTermStructure {
			public:
				QleSpreadedSurvivalProbabilityCurve(const QleProps& properties, const QleDptsHandle& referenceCurve,
						const std::vector<QuantLib::Date>& dates, const std::vector<QleQuoteHandle>& spreads,
						const std::string& extrapolation, bool permanent);
		};

		class QleMultiSectionDefaultCurve : public DefaultProbabilityTermStructure {
			public:
				QleMultiSectionDefaultCurve(const QleProps& properties, const std::vector<QleDptsHandle>& sourceCurves,
						const std::vector<QleQuoteHandle>& recoveryRates, const std::vector<QuantLib::Date>& switchDates,
						const QleQuoteHandle& recoveryRate, const QuantLib::DayCounter& dayCounter, bool extrapolate,
						bool permanent);
		};

		class QleGeneratorDefaultCurve : public DefaultProbabilityTermStructure {
			public:
				QleGeneratorDefaultCurve(const QleProps& properties, const std::string& matrixType,
						const QuantLib::Matrix& matrix, QuantLib::Size initialState, const QuantLib::Date& referenceDate,
						const QuantLib::DayCounter& dayCounter, bool permanent);
		};

		// black volatility

		class QleBlackInvertedVol : public BlackVolTermStructure {
			public:
				QleBlackInvertedVol(const QleProps& properties, const QleBlackVolHandle& vol, bool permanent);
		};

		class QleBlackMonotoneVarVol : public BlackVolTermStructure {
			public:
				QleBlackMonotoneVarVol(const QleProps& properties, const QleBlackVolHandle& vol,
						const std::vector<QuantLib::Time>& timePoints, bool permanent);
		};

		class QleBlackVolConstantSpread : public BlackVolTermStructure {
			public:
				QleBlackVolConstantSpread(const QleProps& properties, const QleBlackVolHandle& atm,
						const QleBlackVolHandle& surface, bool permanent);
		};

		class QleBlackVarianceCurve3 : public BlackVolTermStructure {
			public:
				QleBlackVarianceCurve3(const QleProps& properties, QuantLib::Natural settlementDays,
						const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention bdc,
						const QuantLib::DayCounter& dayCounter, const std::vector<QuantLib::Time>& times,
						const std::vector<QleQuoteHandle>& vols, bool requireMonotoneVariance, bool permanent);
		};

		class QleBlackVarianceSurfaceMoneynessSpot : public BlackVolTermStructure {
			public:
				QleBlackVarianceSurfaceMoneynessSpot(const QleProps& properties, const QuantLib::Date& referenceDate,
						const QuantLib::Calendar& calendar, const QleQuoteHandle& spot,
						const std::vector<QuantLib::Time>& times, const std::vector<QuantLib::Real>& moneyness,
						const std::vector<std::vector<QleQuoteHandle> >& vols, const QuantLib::DayCounter& dayCounter,
						bool stickyStrike, bool flatExtrapMoneyness, bool permanent);
		};

		class QleBlackVarianceSurfaceMoneynessSpotFloating : public BlackVolTermStructure {
			public:
				QleBlackVarianceSurfaceMoneynessSpotFloating(const QleProps& properties, const QuantLib::Calendar& calendar, const QleQuoteHandle& spot,
						const std::vector<QuantLib::Time>& times, const std::vector<QuantLib::Real>& moneyness,
						const std::vector<std::vector<QleQuoteHandle> >& vols, const QuantLib::DayCounter& dayCounter,
						bool stickyStrike, bool flatExtrapMoneyness, bool permanent);
		};

		class QleBlackVarianceSurfaceMoneynessForward : public BlackVolTermStructure {
			public:
				QleBlackVarianceSurfaceMoneynessForward(const QleProps& properties, const QuantLib::Date& referenceDate,
						const QuantLib::Calendar& calendar, const QleQuoteHandle& spot,
						const std::vector<QuantLib::Time>& times, const std::vector<QuantLib::Real>& moneyness,
						const std::vector<std::vector<QleQuoteHandle> >& vols, const QuantLib::DayCounter& dayCounter,
						const QleYtsHandle& forTS, const QleYtsHandle& domTS,
						bool stickyStrike, bool flatExtrapMoneyness, bool permanent);
		};

		class QleBlackVarianceSurfaceMoneynessForwardFloating : public BlackVolTermStructure {
			public:
				QleBlackVarianceSurfaceMoneynessForwardFloating(const QleProps& properties, const QuantLib::Calendar& calendar, const QleQuoteHandle& spot,
						const std::vector<QuantLib::Time>& times, const std::vector<QuantLib::Real>& moneyness,
						const std::vector<std::vector<QleQuoteHandle> >& vols, const QuantLib::DayCounter& dayCounter,
						const QleYtsHandle& forTS, const QleYtsHandle& domTS,
						bool stickyStrike, bool flatExtrapMoneyness, bool permanent);
		};

		class QleBlackVarianceSurfaceSparse : public BlackVolTermStructure {
			public:
				QleBlackVarianceSurfaceSparse(const QleProps& properties, const QuantLib::Date& referenceDate,
						const QuantLib::Calendar& calendar, const std::vector<QuantLib::Date>& dates,
						const std::vector<QuantLib::Real>& strikes, const std::vector<QuantLib::Real>& vols,
						const QuantLib::DayCounter& dayCounter, bool permanent);
		};

		class QleFxBlackVannaVolgaSurface : public BlackVolTermStructure {
			public:
				QleFxBlackVannaVolgaSurface(const QleProps& properties, const QuantLib::Date& referenceDate,
						const std::vector<QuantLib::Date>& dates, const std::vector<QuantLib::Real>& atmVols,
						const std::vector<QuantLib::Real>& rr, const std::vector<QuantLib::Real>& bf,
						const QuantLib::DayCounter& dayCounter, const QuantLib::Calendar& calendar,
						const QleQuoteHandle& fxSpot, const QleYtsHandle& domesticTS, const QleYtsHandle& foreignTS,
						bool firstApprox, bool permanent);
		};

		class QleSpreadedBlackVolatilityCurve : public BlackVolTermStructure {
			public:
				QleSpreadedBlackVolatilityCurve(const QleProps& properties, const QleBlackVolHandle& referenceVol,
						const std::vector<QuantLib::Time>& times, const std::vector<QleQuoteHandle>& volSpreads,
						bool useAtmReferenceVolsOnly, bool permanent);
		};

		class QleBlackVolatilityWithATM : public BlackVolTermStructure {
			public:
				QleBlackVolatilityWithATM(const QleProps& properties, const QleBlackVolHandle& surface,
						const QleQuoteHandle& spot, const QleYtsHandle& yield1, const QleYtsHandle& yield2,
						bool permanent);
		};

		// optionlet / swaption volatility

		class QleSpreadedOptionletVolatility : public OptionletVolatilityStructure {
			public:
				QleSpreadedOptionletVolatility(const QleProps& properties, const QleOptionletVolHandle& baseVol,
						const QleQuoteHandle& spread, bool permanent);
		};

		class QleOptionletCurve : public OptionletVolatilityStructure {
			public:
				QleOptionletCurve(const QleProps& properties, const std::vector<QuantLib::Date>& dates,
						const std::vector<QuantLib::Real>& vols, QuantLib::BusinessDayConvention bdc,
						const QuantLib::DayCounter& dayCounter, const QuantLib::Calendar& calendar,
						const std::string& volatilityType, QuantLib::Real displacement, bool flatFirstPeriod,
						bool permanent);
		};

		class QleProxyOptionletVolatility : public OptionletVolatilityStructure {
			public:
				QleProxyOptionletVolatility(const QleProps& properties, const QleOptionletVolHandle& baseVol,
						const boost::shared_ptr<QuantLib::IborIndex>& baseIndex,
						const boost::shared_ptr<QuantLib::IborIndex>& targetIndex, QuantLib::Real scalingFactor,
						bool permanent);
		};

		class QleSwaptionVolatilityConstantSpread : public SwaptionVolatilityStructure {
			public:
				QleSwaptionVolatilityConstantSpread(const QleProps& properties, const QleSwaptionVolHandle& atm,
						const QleSwaptionVolHandle& cube, bool permanent);
		};

		class QleAtmAdjustedSmileSection : public SmileSection {
			public:
				QleAtmAdjustedSmileSection(const QleProps& properties, const boost::shared_ptr<QuantLib::SmileSection>& base,
						QuantLib::Real baseAtmLevel, QuantLib::Real targetAtmLevel, bool permanent);
		};

		class QleSpreadedSmileSection : public SmileSection {
			public:
				QleSpreadedSmileSection(const QleProps& properties, const boost::shared_ptr<QuantLib::SmileSection>& base,
						const QleQuoteHandle& spread, bool permanent);
		};

		class QleBlackTriangulationATMVol : public BlackVolTermStructure {
			public:
				QleBlackTriangulationATMVol(const QleProps& properties, const QleBlackVolHandle& vol1, const QleBlackVolHandle& vol2,
						const QuantLib::Handle<QuantExt::CorrelationTermStructure>& rho, bool staticVol2, bool permanent);
		};

		class QleCapFloorTermVolSurfaceExact : public CapFloorTermVolatilityStructure {
			public:
				QleCapFloorTermVolSurfaceExact(const QleProps& properties, QuantLib::Natural settlementDays,
						const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention bdc,
						const std::vector<QuantLib::Period>& optionTenors, const std::vector<QuantLib::Rate>& strikes,
						const std::vector<std::vector<QleQuoteHandle> >& vols, const QuantLib::DayCounter& dc,
						const std::string& interpolation, bool permanent);
		};

		class QleOptionletStripper1 : public OptionletStripper {
			public:
				QleOptionletStripper1(const QleProps& properties,
						const boost::shared_ptr<QuantLib::CapFloorTermVolatilityStructure>& surface,
						const boost::shared_ptr<QuantLib::IborIndex>& index, QuantLib::Rate switchStrike,
						QuantLib::Real accuracy, QuantLib::Natural maxIterations, const QleYtsHandle& discount,
						const std::string& volatilityType, QuantLib::Real displacement, bool permanent);
		};

		class QleStrippedOptionletAdapter : public OptionletVolatilityStructure {
			public:
				QleStrippedOptionletAdapter(const QleProps& properties,
						const boost::shared_ptr<QuantLib::StrippedOptionletBase>& stripper,
						const std::string& timeInterpolation, const std::string& smileInterpolation, bool permanent);
		};

}

#endif
