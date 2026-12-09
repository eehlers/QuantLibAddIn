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

#ifndef qla_qle_engines_hpp
#define qla_qle_engines_hpp

#include <qlo/pricingengines.hpp>
#include <ql/currency.hpp>
#include <ql/handle.hpp>
#include <ql/quote.hpp>
#include <ql/time/date.hpp>
#include <ql/time/period.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <ql/termstructures/defaulttermstructure.hpp>
#include <ql/termstructures/volatility/swaption/swaptionvolstructure.hpp>
#include <ql/termstructures/volatility/inflation/cpivolatilitystructure.hpp>
#include <ql/termstructures/volatility/equityfx/blackvoltermstructure.hpp>
#include <qle/termstructures/creditvolcurve.hpp>
#include <ql/termstructures/volatility/inflation/yoyinflationoptionletvolatilitystructure.hpp>
#include <vector>

namespace QuantLib {
		class GeneralizedBlackScholesProcess;
		class Index;
}

namespace QuantExt {
		class EquityIndex2;
		class CorrelationTermStructure;
}

namespace QuantLibAddin {

		typedef boost::shared_ptr<ObjectHandler::ValueObject> QleEProps;
		typedef QuantLib::Handle<QuantLib::YieldTermStructure> QleYTS;
		typedef QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure> QleDTS;
		typedef QuantLib::Handle<QuantLib::Quote> QleQ;
		typedef boost::shared_ptr<QuantLib::GeneralizedBlackScholesProcess> QleGBSP;

#define QLE_ENGINE(NAME, ...) \
		class NAME : public PricingEngine { \
			public: \
				NAME(const QleEProps& properties, __VA_ARGS__, bool permanent); \
		};

		class QleCashPositionEngine : public PricingEngine {
			public:
				QleCashPositionEngine(const QleEProps& properties, bool permanent);
		};

		QLE_ENGINE(QleDepositEngine, const QleYTS& discountCurve)
		QLE_ENGINE(QleDiscountingFxForwardEngine, const QuantLib::Currency& ccy1, const QleYTS& curve1,
							 const QuantLib::Currency& ccy2, const QleYTS& curve2, const QleQ& spotFx)
		QLE_ENGINE(QleCrossCcySwapEngine, const QuantLib::Currency& ccy1, const QleYTS& curve1,
							 const QuantLib::Currency& ccy2, const QleYTS& curve2, const QleQ& spotFx)
		QLE_ENGINE(QleDiscountingEquityForwardEngine, const boost::shared_ptr<QuantExt::EquityIndex2>& equityIndex,
							 const QleYTS& discountCurve)
		QLE_ENGINE(QleDiscountingCommodityForwardEngine, const QleYTS& discountCurve)
		QLE_ENGINE(QleDiscountingRiskyBondEngine, const QleYTS& discountCurve, const QleDTS& defaultCurve,
							 const QleQ& recoveryRate, const QleQ& securitySpread, const QuantLib::Period& timestepPeriod)
		QLE_ENGINE(QleDiscountingForwardBondEngine, const QleYTS& discountCurve, const QleDTS& creditCurve,
							 const QleQ& conversionFactor)
		QLE_ENGINE(QleDiscountingBondTRSEngine, const QleYTS& discountCurve, bool treatSecuritySpreadAsCreditSpread,
							 bool survivalWeightedFundingReturnCashflows)
		QLE_ENGINE(QleDiscountingBondFutureEngine, const QleYTS& discountCurve, const QleQ& conversionFactor)
		QLE_ENGINE(QleDiscountingBondRepoEngine, const QleYTS& repoCurve, bool includeSecurityLeg)
		QLE_ENGINE(QleAccrualBondRepoEngine, bool includeSecurityLeg)
		QLE_ENGINE(QlePaymentDiscountingEngine, const QleYTS& discountCurve, const QleQ& spotFx)
		QLE_ENGINE(QleDiscountingSwapEngineDeltaGamma, const QleYTS& discountCurve,
							 const std::vector<QuantLib::Real>& bucketTimes, bool computeDelta, bool computeGamma, bool computeBPS,
							 bool linearInZero)
		QLE_ENGINE(QleDiscountingCurrencySwapEngineDeltaGamma, const std::vector<QleYTS>& discountCurves,
							 const std::vector<QleQ>& fxQuotes, const std::vector<QuantLib::Currency>& currencies,
							 const QuantLib::Currency& npvCurrency, const std::vector<QuantLib::Real>& bucketTimes,
							 bool computeDelta, bool computeGamma, bool linearInZero)
		QLE_ENGINE(QleDiscountingFxForwardEngineDeltaGamma, const QuantLib::Currency& domCcy, const QleYTS& domCurve,
							 const QuantLib::Currency& forCcy, const QleYTS& forCurve, const QleQ& spotFx,
							 const std::vector<QuantLib::Real>& bucketTimes, bool computeDelta, bool computeGamma, bool linearInZero)
		QLE_ENGINE(QleAnalyticEuropeanEngine, const QleGBSP& process, bool flipResults)
		QLE_ENGINE(QleAnalyticEuropeanForwardEngine, const QleGBSP& process)
		QLE_ENGINE(QleAnalyticCashSettledEuropeanEngine, const QleGBSP& process, bool flipResults)
		QLE_ENGINE(QleAnalyticDigitalAmericanEngine, const QleGBSP& process, const QuantLib::Date& payDate,
							 bool flipResults, bool knockOut)
		QLE_ENGINE(QleAnalyticBarrierEngine, const QleGBSP& process, const QuantLib::Date& paymentDate)
		QLE_ENGINE(QleAnalyticDoubleBarrierEngine, const QleGBSP& process, const QuantLib::Date& paymentDate,
							 QuantLib::Natural series)
		QLE_ENGINE(QleAnalyticDoubleBarrierBinaryEngine, const QleGBSP& process, const QuantLib::Date& payDate,
							 bool flipResults)
		QLE_ENGINE(QleBaroneAdesiWhaleyEngine, const QleGBSP& process)
		QLE_ENGINE(QleCashSettledAmericanEngine, const boost::shared_ptr<QuantLib::PricingEngine>& underlyingEngine,
							 const QleYTS& discountCurve, const QleGBSP& process)
		QLE_ENGINE(QleFxDigitalCallSpreadEngine, const QleGBSP& process, bool flipResults, QuantLib::Real eps)
		QLE_ENGINE(QleAnalyticOutperformanceOptionEngine, const QleGBSP& process1, const QleGBSP& process2,
							 const QuantLib::Handle<QuantExt::CorrelationTermStructure>& correlation,
							 QuantLib::Natural integrationPoints)
		QLE_ENGINE(QleAnalyticEuropeanEngineDeltaGamma, const QleGBSP& process,
							 const std::vector<QuantLib::Real>& bucketTimesDeltaGamma,
							 const std::vector<QuantLib::Real>& bucketTimesVega, bool computeDeltaVega, bool computeGamma,
							 bool linearInZero)
		QLE_ENGINE(QleBlackBondOptionEngine, const QleYTS& discountCurve,
							 const QuantLib::Handle<QuantLib::SwaptionVolatilityStructure>& volatility,
							 const QleYTS& underlyingReferenceCurve)
		QLE_ENGINE(QleBlackSwaptionEngineDeltaGamma, const QleYTS& discountCurve,
							 const QuantLib::Handle<QuantLib::SwaptionVolatilityStructure>& volatility, bool bachelier,
							 const std::vector<QuantLib::Real>& bucketTimesDeltaGamma,
							 const std::vector<QuantLib::Real>& bucketTimesVegaOpt,
							 const std::vector<QuantLib::Real>& bucketTimesVegaUnd, bool computeDeltaVega, bool computeGamma,
							 bool linearInZero)
		QLE_ENGINE(QleMidPointIndexCdsEngineConstituents,
							 const std::vector<QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure> >& defaultCurves,
							 const std::vector<QuantLib::Real>& recoveryRates, const QleYTS& discountCurve)
		QLE_ENGINE(QleBlackCdsOptionEngine, const QleDTS& probability, QuantLib::Real recovery,
							 const QleYTS& discountSwapCurrency, const QleYTS& discountTradeCollateral,
							 const QuantLib::Handle<QuantExt::CreditVolCurve>& volatility)
		QLE_ENGINE(QleBlackIndexCdsOptionEngine, const QleDTS& probability, QuantLib::Real recovery,
							 const QleYTS& discountSwapCurrency, const QleYTS& discountTradeCollateral,
							 const QuantLib::Handle<QuantExt::CreditVolCurve>& volatility)
		QLE_ENGINE(QleNumericalIntegrationIndexCdsOptionEngine, const QleDTS& probability, QuantLib::Real recovery,
							 const QleYTS& discountSwapCurrency, const QleYTS& discountTradeCollateral,
							 const QuantLib::Handle<QuantExt::CreditVolCurve>& volatility)
		QLE_ENGINE(QleMidPointIndexCdsEngine, const QleDTS& defaultCurve, QuantLib::Real recoveryRate,
							 const QleYTS& discountCurve)
		QLE_ENGINE(QleDiscountingCreditLinkedSwapEngine, const QleYTS& irCurve, const QleDTS& creditCurve,
							 const QleQ& marketRecovery, QuantLib::Natural timeStepsPerYear, bool generateAdditionalResults)
		QLE_ENGINE(QleCPICapFloorEngine, const QleYTS& discountCurve,
							 const QuantLib::Handle<QuantLib::CPIVolatilitySurface>& surface, bool bachelier)
		QLE_ENGINE(QleYoYInflationBlackCapFloorEngine, const boost::shared_ptr<QuantLib::Index>& index,
							 const QuantLib::Handle<QuantLib::YoYOptionletVolatilitySurface>& vol, const QleYTS& discountCurve)
		QLE_ENGINE(QleYoYInflationUnitDisplacedBlackCapFloorEngine, const boost::shared_ptr<QuantLib::Index>& index,
							 const QuantLib::Handle<QuantLib::YoYOptionletVolatilitySurface>& vol, const QleYTS& discountCurve)
		QLE_ENGINE(QleYoYInflationBachelierCapFloorEngine, const boost::shared_ptr<QuantLib::Index>& index,
							 const QuantLib::Handle<QuantLib::YoYOptionletVolatilitySurface>& vol, const QleYTS& discountCurve)
		QLE_ENGINE(QleCommoditySwaptionEngine, const QleYTS& discountCurve,
							 const QuantLib::Handle<QuantLib::BlackVolTermStructure>& vol, QuantLib::Real beta)
		QLE_ENGINE(QleCommodityAveragePriceOptionAnalyticalEngine, const QleYTS& discountCurve,
							 const QuantLib::Handle<QuantLib::BlackVolTermStructure>& vol, QuantLib::Real beta)
		QLE_ENGINE(QleCommoditySpreadOptionAnalyticalEngine, const QleYTS& discountCurve,
							 const QuantLib::Handle<QuantLib::BlackVolTermStructure>& volLong,
							 const QuantLib::Handle<QuantLib::BlackVolTermStructure>& volShort,
							 const QuantLib::Handle<QuantExt::CorrelationTermStructure>& rho, QuantLib::Real beta)
		QLE_ENGINE(QleGeneralisedReplicatingVarianceSwapEngine, const boost::shared_ptr<QuantLib::Index>& index,
							 const QleGBSP& process, const QleYTS& discountCurve)
		QLE_ENGINE(QlePairwiseVarianceSwapEngine, const boost::shared_ptr<QuantLib::Index>& index1,
							 const boost::shared_ptr<QuantLib::Index>& index2, const QleGBSP& process1, const QleGBSP& process2,
							 const QleYTS& discountCurve, const QleQ& correlation)

		QLE_ENGINE(QleAnalyticEuropeanEngineDiscount, const QleGBSP& process, const QleYTS& discountCurve, bool flipResults)
		QLE_ENGINE(QleAnalyticEuropeanForwardEngineDiscount, const QleGBSP& process, const QleYTS& discountCurve)
		QLE_ENGINE(QleAnalyticCashSettledEuropeanEngineDiscount, const QleGBSP& process, const QleYTS& discountCurve, bool flipResults)
		QLE_ENGINE(QleDiscountingRiskyBondEngineSpread, const QleYTS& discountCurve, const QleQ& securitySpread,
				const QuantLib::Period& timestepPeriod)
		QLE_ENGINE(QleBlackSwaptionEngineDeltaGammaQuote, const QleYTS& discountCurve, const QleQ& volatility, bool bachelier,
				const QuantLib::DayCounter& dayCounter, QuantLib::Real displacement)

#undef QLE_ENGINE

}

#endif
