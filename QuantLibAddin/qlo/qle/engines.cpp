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

#include <qlo/qle/engines.hpp>

#include <ql/processes/blackscholesprocess.hpp>
#include <qle/indexes/equityindex.hpp>
#include <qle/termstructures/correlationtermstructure.hpp>
#include <qle/pricingengines/accrualbondrepoengine.hpp>
#include <qle/pricingengines/analyticbarrierengine.hpp>
#include <qle/pricingengines/analyticcashsettledeuropeanengine.hpp>
#include <qle/pricingengines/analyticdigitalamericanengine.hpp>
#include <qle/pricingengines/analyticdoublebarrierbinaryengine.hpp>
#include <qle/pricingengines/analyticdoublebarrierengine.hpp>
#include <qle/pricingengines/analyticeuropeanengine.hpp>
#include <qle/pricingengines/analyticeuropeanenginedeltagamma.hpp>
#include <qle/pricingengines/analyticeuropeanforwardengine.hpp>
#include <qle/pricingengines/analyticoutperformanceoptionengine.hpp>
#include <qle/pricingengines/baroneadesiwhaleyengine.hpp>
#include <qle/pricingengines/blackbondoptionengine.hpp>
#include <qle/pricingengines/blackswaptionenginedeltagamma.hpp>
#include <qle/pricingengines/cashpositionengine.hpp>
#include <qle/pricingengines/cashsettledamericanengine.hpp>
#include <qle/pricingengines/commodityapoengine.hpp>
#include <qle/pricingengines/commodityspreadoptionengine.hpp>
#include <qle/pricingengines/commodityswaptionengine.hpp>
#include <qle/pricingengines/cpibacheliercapfloorengine.hpp>
#include <qle/pricingengines/cpiblackcapfloorengine.hpp>
#include <qle/pricingengines/crossccyswapengine.hpp>
#include <qle/pricingengines/depositengine.hpp>
#include <qle/pricingengines/discountingbondfutureengine.hpp>
#include <qle/pricingengines/discountingbondrepoengine.hpp>
#include <qle/pricingengines/discountingbondtrsengine.hpp>
#include <qle/pricingengines/discountingcommodityforwardengine.hpp>
#include <qle/pricingengines/discountingcreditlinkedswapengine.hpp>
#include <qle/pricingengines/discountingcurrencyswapenginedeltagamma.hpp>
#include <qle/pricingengines/discountingequityforwardengine.hpp>
#include <qle/pricingengines/discountingforwardbondengine.hpp>
#include <qle/pricingengines/discountingfxforwardengine.hpp>
#include <qle/pricingengines/discountingfxforwardenginedeltagamma.hpp>
#include <qle/pricingengines/discountingriskybondengine.hpp>
#include <qle/pricingengines/discountingswapenginedeltagamma.hpp>
#include <qle/pricingengines/fxdigitalcallspreadengine.hpp>
#include <qle/pricingengines/midpointindexcdsengine.hpp>
#include <qle/pricingengines/pairwisevarianceswapengine.hpp>
#include <qle/pricingengines/paymentdiscountingengine.hpp>
#include <qle/pricingengines/varianceswapgeneralreplicationengine.hpp>
#include <qle/pricingengines/blackcdsoptionengine.hpp>
#include <qle/pricingengines/blackindexcdsoptionengine.hpp>
#include <qle/pricingengines/numericalintegrationindexcdsoptionengine.hpp>
#include <qle/pricingengines/inflationcapfloorengines.hpp>
#include <ql/indexes/inflationindex.hpp>

namespace QuantLibAddin {

#define QLE_SET(EXPR) \
		: PricingEngine(properties, permanent) { \
				libraryObject_ = boost::shared_ptr<QuantLib::PricingEngine>(EXPR); \
		}

		QleCashPositionEngine::QleCashPositionEngine(const QleEProps& properties, bool permanent)
		QLE_SET(new QuantExt::CashPositionEngine())

		QleDepositEngine::QleDepositEngine(const QleEProps& properties, const QleYTS& discountCurve, bool permanent)
		QLE_SET(new QuantExt::DepositEngine(discountCurve))

		QleDiscountingFxForwardEngine::QleDiscountingFxForwardEngine(const QleEProps& properties,
				const QuantLib::Currency& ccy1, const QleYTS& curve1, const QuantLib::Currency& ccy2, const QleYTS& curve2,
				const QleQ& spotFx, bool permanent)
		QLE_SET(new QuantExt::DiscountingFxForwardEngine(ccy1, curve1, ccy2, curve2, spotFx))

		QleCrossCcySwapEngine::QleCrossCcySwapEngine(const QleEProps& properties,
				const QuantLib::Currency& ccy1, const QleYTS& curve1, const QuantLib::Currency& ccy2, const QleYTS& curve2,
				const QleQ& spotFx, bool permanent)
		QLE_SET(new QuantExt::CrossCcySwapEngine(ccy1, curve1, ccy2, curve2, spotFx))

		QleDiscountingEquityForwardEngine::QleDiscountingEquityForwardEngine(const QleEProps& properties,
				const boost::shared_ptr<QuantExt::EquityIndex2>& equityIndex, const QleYTS& discountCurve, bool permanent)
		QLE_SET(new QuantExt::DiscountingEquityForwardEngine(QuantLib::Handle<QuantExt::EquityIndex2>(equityIndex), discountCurve))

		QleDiscountingCommodityForwardEngine::QleDiscountingCommodityForwardEngine(const QleEProps& properties,
				const QleYTS& discountCurve, bool permanent)
		QLE_SET(new QuantExt::DiscountingCommodityForwardEngine(discountCurve))

		QleDiscountingRiskyBondEngine::QleDiscountingRiskyBondEngine(const QleEProps& properties,
				const QleYTS& discountCurve, const QleDTS& defaultCurve, const QleQ& recoveryRate, const QleQ& securitySpread,
				const QuantLib::Period& timestepPeriod, bool permanent)
		QLE_SET(new QuantExt::DiscountingRiskyBondEngine(discountCurve, defaultCurve, recoveryRate, securitySpread, timestepPeriod))

		QleDiscountingForwardBondEngine::QleDiscountingForwardBondEngine(const QleEProps& properties,
				const QleYTS& discountCurve, const QleDTS& creditCurve, const QleQ& conversionFactor, bool permanent)
		QLE_SET(new QuantExt::DiscountingForwardBondEngine(discountCurve, creditCurve, conversionFactor))

		QleDiscountingBondTRSEngine::QleDiscountingBondTRSEngine(const QleEProps& properties,
				const QleYTS& discountCurve, bool treatSecuritySpreadAsCreditSpread,
				bool survivalWeightedFundingReturnCashflows, bool permanent)
		QLE_SET(new QuantExt::DiscountingBondTRSEngine(discountCurve, treatSecuritySpreadAsCreditSpread,
																									 survivalWeightedFundingReturnCashflows))

		QleDiscountingBondFutureEngine::QleDiscountingBondFutureEngine(const QleEProps& properties,
				const QleYTS& discountCurve, const QleQ& conversionFactor, bool permanent)
		QLE_SET(new QuantExt::DiscountingBondFutureEngine(discountCurve, conversionFactor))

		QleDiscountingBondRepoEngine::QleDiscountingBondRepoEngine(const QleEProps& properties,
				const QleYTS& repoCurve, bool includeSecurityLeg, bool permanent)
		QLE_SET(new QuantExt::DiscountingBondRepoEngine(repoCurve, includeSecurityLeg))

		QleAccrualBondRepoEngine::QleAccrualBondRepoEngine(const QleEProps& properties, bool includeSecurityLeg,
				bool permanent)
		QLE_SET(new QuantExt::AccrualBondRepoEngine(includeSecurityLeg))

		QlePaymentDiscountingEngine::QlePaymentDiscountingEngine(const QleEProps& properties,
				const QleYTS& discountCurve, const QleQ& spotFx, bool permanent)
		QLE_SET(new QuantExt::PaymentDiscountingEngine(discountCurve, spotFx))

		QleDiscountingSwapEngineDeltaGamma::QleDiscountingSwapEngineDeltaGamma(const QleEProps& properties,
				const QleYTS& discountCurve, const std::vector<QuantLib::Real>& bucketTimes, bool computeDelta,
				bool computeGamma, bool computeBPS, bool linearInZero, bool permanent)
		QLE_SET(new QuantExt::DiscountingSwapEngineDeltaGamma(discountCurve, bucketTimes, computeDelta, computeGamma,
																													computeBPS, linearInZero))

		QleDiscountingCurrencySwapEngineDeltaGamma::QleDiscountingCurrencySwapEngineDeltaGamma(
				const QleEProps& properties, const std::vector<QleYTS>& discountCurves, const std::vector<QleQ>& fxQuotes,
				const std::vector<QuantLib::Currency>& currencies, const QuantLib::Currency& npvCurrency,
				const std::vector<QuantLib::Real>& bucketTimes, bool computeDelta, bool computeGamma, bool linearInZero,
				bool permanent)
		QLE_SET(new QuantExt::DiscountingCurrencySwapEngineDeltaGamma(discountCurves, fxQuotes, currencies, npvCurrency,
																																	bucketTimes, computeDelta, computeGamma,
																																	linearInZero))

		QleDiscountingFxForwardEngineDeltaGamma::QleDiscountingFxForwardEngineDeltaGamma(const QleEProps& properties,
				const QuantLib::Currency& domCcy, const QleYTS& domCurve, const QuantLib::Currency& forCcy,
				const QleYTS& forCurve, const QleQ& spotFx, const std::vector<QuantLib::Real>& bucketTimes,
				bool computeDelta, bool computeGamma, bool linearInZero, bool permanent)
		QLE_SET(new QuantExt::DiscountingFxForwardEngineDeltaGamma(domCcy, domCurve, forCcy, forCurve, spotFx,
																															 bucketTimes, computeDelta, computeGamma,
																															 linearInZero))

		QleAnalyticEuropeanEngine::QleAnalyticEuropeanEngine(const QleEProps& properties, const QleGBSP& process,
				bool flipResults, bool permanent)
		QLE_SET(new QuantExt::AnalyticEuropeanEngine(process, flipResults))

		QleAnalyticEuropeanForwardEngine::QleAnalyticEuropeanForwardEngine(const QleEProps& properties,
				const QleGBSP& process, bool permanent)
		QLE_SET(new QuantExt::AnalyticEuropeanForwardEngine(process))

		QleAnalyticCashSettledEuropeanEngine::QleAnalyticCashSettledEuropeanEngine(const QleEProps& properties,
				const QleGBSP& process, bool flipResults, bool permanent)
		QLE_SET(new QuantExt::AnalyticCashSettledEuropeanEngine(process, flipResults))

		namespace {
				QuantLib::PricingEngine* makeDigitalAmerican(const QleGBSP& p, const QuantLib::Date& d, bool flip, bool ko) {
						if (ko)
								return new QuantExt::AnalyticDigitalAmericanKOEngine(p, d, flip);
						return new QuantExt::AnalyticDigitalAmericanEngine(p, d, flip);
				}
				QuantLib::PricingEngine* makeBlackSwaptionDG(const QleYTS& dc,
																										 const QuantLib::Handle<QuantLib::SwaptionVolatilityStructure>& v,
																										 bool bachelier, const std::vector<QuantLib::Real>& b1,
																										 const std::vector<QuantLib::Real>& b2,
																										 const std::vector<QuantLib::Real>& b3, bool dv, bool g, bool lz) {
						if (bachelier)
								return new QuantExt::BachelierSwaptionEngineDeltaGamma(dc, v, b1, b2, b3, dv, g, lz);
						return new QuantExt::BlackSwaptionEngineDeltaGamma(dc, v, b1, b2, b3, dv, g, lz);
				}
				QuantLib::PricingEngine* makeCPICapFloor(const QleYTS& dc,
																								 const QuantLib::Handle<QuantLib::CPIVolatilitySurface>& s,
																								 bool bachelier) {
						if (bachelier)
								return new QuantExt::CPIBachelierCapFloorEngine(dc, s);
						return new QuantExt::CPIBlackCapFloorEngine(dc, s);
				}
		}

		QleAnalyticDigitalAmericanEngine::QleAnalyticDigitalAmericanEngine(const QleEProps& properties,
				const QleGBSP& process, const QuantLib::Date& payDate, bool flipResults, bool knockOut, bool permanent)
		QLE_SET(makeDigitalAmerican(process, payDate, flipResults, knockOut))

		QleAnalyticBarrierEngine::QleAnalyticBarrierEngine(const QleEProps& properties, const QleGBSP& process,
				const QuantLib::Date& paymentDate, bool permanent)
		QLE_SET(new QuantExt::AnalyticBarrierEngine(process, paymentDate))

		QleAnalyticDoubleBarrierEngine::QleAnalyticDoubleBarrierEngine(const QleEProps& properties,
				const QleGBSP& process, const QuantLib::Date& paymentDate, QuantLib::Natural series, bool permanent)
		QLE_SET(new QuantExt::AnalyticDoubleBarrierEngine(process, paymentDate, static_cast<int>(series)))

		QleAnalyticDoubleBarrierBinaryEngine::QleAnalyticDoubleBarrierBinaryEngine(const QleEProps& properties,
				const QleGBSP& process, const QuantLib::Date& payDate, bool flipResults, bool permanent)
		QLE_SET(new QuantExt::AnalyticDoubleBarrierBinaryEngine(process, payDate, flipResults))

		QleBaroneAdesiWhaleyEngine::QleBaroneAdesiWhaleyEngine(const QleEProps& properties, const QleGBSP& process,
				bool permanent)
		QLE_SET(new QuantExt::BaroneAdesiWhaleyApproximationEngine(process))

		QleCashSettledAmericanEngine::QleCashSettledAmericanEngine(const QleEProps& properties,
				const boost::shared_ptr<QuantLib::PricingEngine>& underlyingEngine, const QleYTS& discountCurve,
				const QleGBSP& process, bool permanent)
		QLE_SET(new QuantExt::CashSettledAmericanEngine(underlyingEngine, discountCurve, process))

		QleFxDigitalCallSpreadEngine::QleFxDigitalCallSpreadEngine(const QleEProps& properties, const QleGBSP& process,
				bool flipResults, QuantLib::Real eps, bool permanent)
		QLE_SET(new QuantExt::FxDigitalCallSpreadEngine(process, flipResults, eps))

		QleAnalyticOutperformanceOptionEngine::QleAnalyticOutperformanceOptionEngine(const QleEProps& properties,
				const QleGBSP& process1, const QleGBSP& process2,
				const QuantLib::Handle<QuantExt::CorrelationTermStructure>& correlation, QuantLib::Natural integrationPoints,
				bool permanent)
		QLE_SET(new QuantExt::AnalyticOutperformanceOptionEngine(process1, process2, correlation, integrationPoints))

		QleAnalyticEuropeanEngineDeltaGamma::QleAnalyticEuropeanEngineDeltaGamma(const QleEProps& properties,
				const QleGBSP& process, const std::vector<QuantLib::Real>& bucketTimesDeltaGamma,
				const std::vector<QuantLib::Real>& bucketTimesVega, bool computeDeltaVega, bool computeGamma,
				bool linearInZero, bool permanent)
		QLE_SET(new QuantExt::AnalyticEuropeanEngineDeltaGamma(process, bucketTimesDeltaGamma, bucketTimesVega,
																													 computeDeltaVega, computeGamma, linearInZero))

		QleBlackBondOptionEngine::QleBlackBondOptionEngine(const QleEProps& properties, const QleYTS& discountCurve,
				const QuantLib::Handle<QuantLib::SwaptionVolatilityStructure>& volatility,
				const QleYTS& underlyingReferenceCurve, bool permanent)
		QLE_SET(new QuantExt::BlackBondOptionEngine(discountCurve, volatility, underlyingReferenceCurve))

		QleBlackSwaptionEngineDeltaGamma::QleBlackSwaptionEngineDeltaGamma(const QleEProps& properties,
				const QleYTS& discountCurve, const QuantLib::Handle<QuantLib::SwaptionVolatilityStructure>& volatility,
				bool bachelier, const std::vector<QuantLib::Real>& bucketTimesDeltaGamma,
				const std::vector<QuantLib::Real>& bucketTimesVegaOpt, const std::vector<QuantLib::Real>& bucketTimesVegaUnd,
				bool computeDeltaVega, bool computeGamma, bool linearInZero, bool permanent)
		QLE_SET(makeBlackSwaptionDG(discountCurve, volatility, bachelier, bucketTimesDeltaGamma, bucketTimesVegaOpt,
																bucketTimesVegaUnd, computeDeltaVega, computeGamma, linearInZero))

		QleMidPointIndexCdsEngineConstituents::QleMidPointIndexCdsEngineConstituents(const QleEProps& properties,
				const std::vector<QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure> >& defaultCurves,
				const std::vector<QuantLib::Real>& recoveryRates, const QleYTS& discountCurve, bool permanent)
		QLE_SET(new QuantExt::MidPointIndexCdsEngine(defaultCurves, recoveryRates, discountCurve))

		QleBlackCdsOptionEngine::QleBlackCdsOptionEngine(const QleEProps& properties, const QleDTS& probability, QuantLib::Real recovery,
				const QleYTS& discountSwapCurrency, const QleYTS& discountTradeCollateral,
				const QuantLib::Handle<QuantExt::CreditVolCurve>& volatility, bool permanent)
		QLE_SET(new QuantExt::BlackCdsOptionEngine(probability, recovery, discountSwapCurrency, discountTradeCollateral, volatility))

		QleBlackIndexCdsOptionEngine::QleBlackIndexCdsOptionEngine(const QleEProps& properties, const QleDTS& probability, QuantLib::Real recovery,
				const QleYTS& discountSwapCurrency, const QleYTS& discountTradeCollateral,
				const QuantLib::Handle<QuantExt::CreditVolCurve>& volatility, bool permanent)
		QLE_SET(new QuantExt::BlackIndexCdsOptionEngine(probability, recovery, discountSwapCurrency, discountTradeCollateral, volatility))

		QleNumericalIntegrationIndexCdsOptionEngine::QleNumericalIntegrationIndexCdsOptionEngine(const QleEProps& properties, const QleDTS& probability, QuantLib::Real recovery,
				const QleYTS& discountSwapCurrency, const QleYTS& discountTradeCollateral,
				const QuantLib::Handle<QuantExt::CreditVolCurve>& volatility, bool permanent)
		QLE_SET(new QuantExt::NumericalIntegrationIndexCdsOptionEngine(probability, recovery, discountSwapCurrency, discountTradeCollateral, volatility))

		QleMidPointIndexCdsEngine::QleMidPointIndexCdsEngine(const QleEProps& properties, const QleDTS& defaultCurve,
				QuantLib::Real recoveryRate, const QleYTS& discountCurve, bool permanent)
		QLE_SET(new QuantExt::MidPointIndexCdsEngine(defaultCurve, recoveryRate, discountCurve))

		QleDiscountingCreditLinkedSwapEngine::QleDiscountingCreditLinkedSwapEngine(const QleEProps& properties,
				const QleYTS& irCurve, const QleDTS& creditCurve, const QleQ& marketRecovery,
				QuantLib::Natural timeStepsPerYear, bool generateAdditionalResults, bool permanent)
		QLE_SET(new QuantExt::DiscountingCreditLinkedSwapEngine(irCurve, creditCurve, marketRecovery, timeStepsPerYear,
																														generateAdditionalResults))

		QleCPICapFloorEngine::QleCPICapFloorEngine(const QleEProps& properties, const QleYTS& discountCurve,
				const QuantLib::Handle<QuantLib::CPIVolatilitySurface>& surface, bool bachelier, bool permanent)
		QLE_SET(makeCPICapFloor(discountCurve, surface, bachelier))

		namespace {
				boost::shared_ptr<QuantLib::YoYInflationIndex> qleYoYIndex(const boost::shared_ptr<QuantLib::Index>& index) {
						boost::shared_ptr<QuantLib::YoYInflationIndex> yi = boost::dynamic_pointer_cast<QuantLib::YoYInflationIndex>(index);
						QL_REQUIRE(yi, "index is not a YoYInflationIndex (see qleYoYInflationIndexWrapper)");
						return yi;
				}
		}

		QleYoYInflationBlackCapFloorEngine::QleYoYInflationBlackCapFloorEngine(const QleEProps& properties, const boost::shared_ptr<QuantLib::Index>& index,
				const QuantLib::Handle<QuantLib::YoYOptionletVolatilitySurface>& vol, const QleYTS& discountCurve, bool permanent)
		QLE_SET(new QuantExt::YoYInflationBlackCapFloorEngine(qleYoYIndex(index), vol, discountCurve))

		QleYoYInflationUnitDisplacedBlackCapFloorEngine::QleYoYInflationUnitDisplacedBlackCapFloorEngine(const QleEProps& properties, const boost::shared_ptr<QuantLib::Index>& index,
				const QuantLib::Handle<QuantLib::YoYOptionletVolatilitySurface>& vol, const QleYTS& discountCurve, bool permanent)
		QLE_SET(new QuantExt::YoYInflationUnitDisplacedBlackCapFloorEngine(qleYoYIndex(index), vol, discountCurve))

		QleYoYInflationBachelierCapFloorEngine::QleYoYInflationBachelierCapFloorEngine(const QleEProps& properties, const boost::shared_ptr<QuantLib::Index>& index,
				const QuantLib::Handle<QuantLib::YoYOptionletVolatilitySurface>& vol, const QleYTS& discountCurve, bool permanent)
		QLE_SET(new QuantExt::YoYInflationBachelierCapFloorEngine(qleYoYIndex(index), vol, discountCurve))

		QleCommoditySwaptionEngine::QleCommoditySwaptionEngine(const QleEProps& properties, const QleYTS& discountCurve,
				const QuantLib::Handle<QuantLib::BlackVolTermStructure>& vol, QuantLib::Real beta, bool permanent)
		QLE_SET(new QuantExt::CommoditySwaptionEngine(discountCurve, vol, beta))

		QleCommodityAveragePriceOptionAnalyticalEngine::QleCommodityAveragePriceOptionAnalyticalEngine(
				const QleEProps& properties, const QleYTS& discountCurve,
				const QuantLib::Handle<QuantLib::BlackVolTermStructure>& vol, QuantLib::Real beta, bool permanent)
		QLE_SET(new QuantExt::CommodityAveragePriceOptionAnalyticalEngine(discountCurve, vol, beta))

		QleCommoditySpreadOptionAnalyticalEngine::QleCommoditySpreadOptionAnalyticalEngine(const QleEProps& properties,
				const QleYTS& discountCurve, const QuantLib::Handle<QuantLib::BlackVolTermStructure>& volLong,
				const QuantLib::Handle<QuantLib::BlackVolTermStructure>& volShort,
				const QuantLib::Handle<QuantExt::CorrelationTermStructure>& rho, QuantLib::Real beta, bool permanent)
		QLE_SET(new QuantExt::CommoditySpreadOptionAnalyticalEngine(discountCurve, volLong, volShort, rho, beta))

		QleGeneralisedReplicatingVarianceSwapEngine::QleGeneralisedReplicatingVarianceSwapEngine(
				const QleEProps& properties, const boost::shared_ptr<QuantLib::Index>& index, const QleGBSP& process,
				const QleYTS& discountCurve, bool permanent)
		QLE_SET(new QuantExt::GeneralisedReplicatingVarianceSwapEngine(index, process, discountCurve))

		QlePairwiseVarianceSwapEngine::QlePairwiseVarianceSwapEngine(const QleEProps& properties,
				const boost::shared_ptr<QuantLib::Index>& index1, const boost::shared_ptr<QuantLib::Index>& index2,
				const QleGBSP& process1, const QleGBSP& process2, const QleYTS& discountCurve, const QleQ& correlation,
				bool permanent)
		QLE_SET(new QuantExt::PairwiseVarianceSwapEngine(index1, index2, process1, process2, discountCurve, correlation))

		QleAnalyticEuropeanEngineDiscount::QleAnalyticEuropeanEngineDiscount(const QleEProps& properties,
				const QleGBSP& process, const QleYTS& discountCurve, bool flipResults, bool permanent)
		QLE_SET(new QuantExt::AnalyticEuropeanEngine(process, discountCurve, flipResults))

		QleAnalyticEuropeanForwardEngineDiscount::QleAnalyticEuropeanForwardEngineDiscount(const QleEProps& properties,
				const QleGBSP& process, const QleYTS& discountCurve, bool permanent)
		QLE_SET(new QuantExt::AnalyticEuropeanForwardEngine(process, discountCurve))

		QleAnalyticCashSettledEuropeanEngineDiscount::QleAnalyticCashSettledEuropeanEngineDiscount(const QleEProps& properties,
				const QleGBSP& process, const QleYTS& discountCurve, bool flipResults, bool permanent)
		QLE_SET(new QuantExt::AnalyticCashSettledEuropeanEngine(process, discountCurve, flipResults))

		QleDiscountingRiskyBondEngineSpread::QleDiscountingRiskyBondEngineSpread(const QleEProps& properties,
				const QleYTS& discountCurve, const QleQ& securitySpread, const QuantLib::Period& timestepPeriod, bool permanent)
		QLE_SET(new QuantExt::DiscountingRiskyBondEngine(discountCurve, securitySpread, timestepPeriod))

		QleBlackSwaptionEngineDeltaGammaQuote::QleBlackSwaptionEngineDeltaGammaQuote(const QleEProps& properties,
				const QleYTS& discountCurve, const QleQ& volatility, bool bachelier, const QuantLib::DayCounter& dayCounter,
				QuantLib::Real displacement, bool permanent)
		QLE_SET(bachelier ? static_cast<QuantLib::PricingEngine*>(new QuantExt::BachelierSwaptionEngineDeltaGamma(discountCurve, volatility, dayCounter))
						: static_cast<QuantLib::PricingEngine*>(new QuantExt::BlackSwaptionEngineDeltaGamma(discountCurve, volatility, dayCounter, displacement)))

#undef QLE_SET

}
