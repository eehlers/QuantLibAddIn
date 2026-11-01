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

#ifndef qla_qle_models_hpp
#define qla_qle_models_hpp

#include <oh/libraryobject.hpp>
#include <qlo/pricingengines.hpp>
#include <qlo/termstructures.hpp>
#include <qlo/smilesection.hpp>
#include <qlo/qle/inflation.hpp>
#include <qlo/calibrationhelpers.hpp>
#include <ql/instruments/creditdefaultswap.hpp>
#include <ql/time/schedule.hpp>
#include <ql/index.hpp>
#include <ql/termstructures/volatility/volatilitytype.hpp>
#include <ql/currency.hpp>
#include <ql/handle.hpp>
#include <ql/quote.hpp>
#include <ql/option.hpp>
#include <ql/math/array.hpp>
#include <ql/math/matrix.hpp>
#include <ql/models/calibrationhelper.hpp>
#include <ql/math/optimization/method.hpp>
#include <ql/math/optimization/endcriteria.hpp>
#include <ql/time/date.hpp>
#include <ql/time/daycounter.hpp>
#include <ql/time/businessdayconvention.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <ql/termstructures/defaulttermstructure.hpp>
#include <qle/models/parametrization.hpp>
#include <qle/models/linkablecalibratedmodel.hpp>
#include <qle/termstructures/pricetermstructure.hpp>
#include <string>
#include <vector>

namespace QuantLibAddin {

		typedef boost::shared_ptr<ObjectHandler::ValueObject> QleMProps;
		typedef QuantLib::Handle<QuantLib::YieldTermStructure> QleMYTS;
		typedef QuantLib::Handle<QuantLib::Quote> QleMQ;
		typedef boost::shared_ptr<QuantExt::Parametrization> QleParPtr;
		typedef boost::shared_ptr<QuantExt::LinkableCalibratedModel> QleModPtr;

		class Parametrization : public ObjectHandler::LibraryObject<QuantExt::Parametrization> {
			protected:
				Parametrization(const QleMProps& properties, bool permanent)
				: ObjectHandler::LibraryObject<QuantExt::Parametrization>(properties, permanent) {}
		};

		class LinkableCalibratedModel : public ObjectHandler::LibraryObject<QuantExt::LinkableCalibratedModel> {
			protected:
				LinkableCalibratedModel(const QleMProps& properties, bool permanent)
				: ObjectHandler::LibraryObject<QuantExt::LinkableCalibratedModel>(properties, permanent) {}
		};

#define QLE_PARAM(NAME, ...) \
		class NAME : public Parametrization { \
			public: \
				NAME(const QleMProps& properties, __VA_ARGS__, bool permanent); \
		};
#define QLE_MODEL(NAME, ...) \
		class NAME : public LinkableCalibratedModel { \
			public: \
				NAME(const QleMProps& properties, __VA_ARGS__, bool permanent); \
		};
#define QLE_MENGINE(NAME, ...) \
		class NAME : public PricingEngine { \
			public: \
				NAME(const QleMProps& properties, __VA_ARGS__, bool permanent); \
		};

		QLE_PARAM(QleIrLgm1fConstantParametrization, const QuantLib::Currency& currency, const QleMYTS& termStructure,
							QuantLib::Real alpha, QuantLib::Real kappa)
		QLE_PARAM(QleIrLgm1fPiecewiseConstantParametrization, const QuantLib::Currency& currency, const QleMYTS& termStructure,
							const std::vector<QuantLib::Real>& alphaTimes, const std::vector<QuantLib::Real>& alpha, const std::vector<QuantLib::Real>& kappaTimes,
							const std::vector<QuantLib::Real>& kappa)
		QLE_PARAM(QleIrLgm1fPiecewiseLinearParametrization, const QuantLib::Currency& currency, const QleMYTS& termStructure,
							const std::vector<QuantLib::Real>& alphaTimes, const std::vector<QuantLib::Real>& alpha, const std::vector<QuantLib::Real>& hTimes,
							const std::vector<QuantLib::Real>& h)
		QLE_PARAM(QleFxBsConstantParametrization, const QuantLib::Currency& currency, const QleMQ& fxSpotToday, QuantLib::Real sigma)
		QLE_PARAM(QleFxBsPiecewiseConstantParametrization, const QuantLib::Currency& currency, const QleMQ& fxSpotToday,
							const std::vector<QuantLib::Real>& times, const std::vector<QuantLib::Real>& sigma)
		QLE_PARAM(QleIrLgm1fPiecewiseConstantParametrizationDates, const QuantLib::Currency& currency, const QleMYTS& termStructure,
							const std::vector<QuantLib::Date>& alphaDates, const std::vector<QuantLib::Real>& alpha, const std::vector<QuantLib::Date>& kappaDates, const std::vector<QuantLib::Real>& kappa)
		QLE_PARAM(QleIrLgm1fPiecewiseLinearParametrizationDates, const QuantLib::Currency& currency, const QleMYTS& termStructure,
							const std::vector<QuantLib::Date>& alphaDates, const std::vector<QuantLib::Real>& alpha, const std::vector<QuantLib::Date>& hDates, const std::vector<QuantLib::Real>& h)
		QLE_PARAM(QleFxBsPiecewiseConstantParametrizationDates, const QuantLib::Currency& currency, const QleMQ& fxSpotToday,
							const std::vector<QuantLib::Date>& dates, const std::vector<QuantLib::Real>& sigma, const QleMYTS& domesticTermStructure)
		QLE_PARAM(QleEqBsConstantParametrization, const QuantLib::Currency& currency, const std::string& eqName,
							const QleMQ& eqSpotToday, const QleMQ& fxSpotToday, QuantLib::Real sigma, const QleMYTS& eqIrCurveToday,
							const QleMYTS& eqDivYieldCurveToday)
		QLE_PARAM(QleEqBsPiecewiseConstantParametrization, const QuantLib::Currency& currency, const std::string& eqName,
							const QleMQ& eqSpotToday, const QleMQ& fxSpotToday, const std::vector<QuantLib::Real>& times,
							const std::vector<QuantLib::Real>& sigma, const QleMYTS& eqIrCurveToday, const QleMYTS& eqDivYieldCurveToday)
		QLE_PARAM(QleIrHwConstantParametrization, const QuantLib::Currency& currency, const QleMYTS& termStructure,
							const QuantLib::Matrix& sigma, const std::vector<QuantLib::Real>& kappa)
		QLE_PARAM(QleCommoditySchwartzConstantParametrization, const QuantLib::Currency& currency, const std::string& name,
							const QuantLib::Handle<QuantExt::PriceTermStructure>& priceCurve, const QleMQ& fxSpotToday,
							QuantLib::Real sigma, QuantLib::Real kappa, QuantLib::Real a, bool driftFreeState)
		QLE_PARAM(QleCommoditySchwartzPiecewiseConstantParametrization, const QuantLib::Currency& currency, const std::string& name,
							const QuantLib::Handle<QuantExt::PriceTermStructure>& priceCurve, const QleMQ& fxSpotToday,
							QuantLib::Real sigma, QuantLib::Real kappa, const std::vector<QuantLib::Real>& aTimes,
							const std::vector<QuantLib::Real>& a, bool driftFreeState)
		QLE_PARAM(QleIrCirppConstantWithFellerParametrization, const QuantLib::Currency& currency, const QleMYTS& termStructure,
							QuantLib::Real kappa, QuantLib::Real theta, QuantLib::Real sigma, QuantLib::Real y0, bool shifted,
							bool relaxed, QuantLib::Real fellerFactor, const std::string& name)
		QLE_PARAM(QleCrCirppConstantWithFellerParametrization, const QuantLib::Currency& currency, const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& termStructure,
							QuantLib::Real kappa, QuantLib::Real theta, QuantLib::Real sigma, QuantLib::Real y0, bool shifted,
							bool relaxed, QuantLib::Real fellerFactor, const std::string& name)
		QLE_PARAM(QleIrHwPiecewiseParametrization, const QuantLib::Currency& currency, const QleMYTS& termStructure,
							const std::vector<QuantLib::Real>& times, const QuantLib::Matrix& sigma, const QuantLib::Matrix& kappa,
							const std::string& name)
		QLE_PARAM(QleIrHwPiecewiseStatisticalParametrization, const QuantLib::Currency& currency, const QleMYTS& termStructure,
							const std::vector<QuantLib::Real>& times, const std::vector<QuantLib::Real>& sigma0,
							const std::vector<QuantLib::Real>& kappa, const std::vector<QuantLib::Real>& sigmaRatios,
							const std::vector<QuantLib::Size>& loadingSizes, const std::vector<QuantLib::Real>& loadings,
							const std::string& name)
		QLE_PARAM(QleIrCirppConstantParametrization, const QuantLib::Currency& currency, const QleMYTS& termStructure,
							QuantLib::Real kappa, QuantLib::Real theta, QuantLib::Real sigma, QuantLib::Real y0, bool shifted)

		QLE_MODEL(QleLinearGaussMarkovModel, const QleParPtr& parametrization)
		QLE_MODEL(QleFxBsModel, const QleParPtr& parametrization)
		QLE_MODEL(QleHwModel, const QleParPtr& parametrization)
		QLE_MODEL(QleCommoditySchwartzModel, const QleParPtr& parametrization)
		QLE_MODEL(QleCrossAssetModel, const std::vector<QleParPtr>& parametrizations, const QuantLib::Matrix& correlation)

		class QleLgmImpliedYieldTermStructure : public YieldTermStructure {
			public:
				QleLgmImpliedYieldTermStructure(const QleMProps& properties, const QleModPtr& model,
						const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent);
		};

		class QleLgmImpliedYtsFwdFwdCorrected : public YieldTermStructure {
			public:
				QleLgmImpliedYtsFwdFwdCorrected(const QleMProps& properties, const QleModPtr& model, const QleMYTS& targetCurve,
						const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent);
		};

		class QleLgmImpliedYtsSpotCorrected : public YieldTermStructure {
			public:
				QleLgmImpliedYtsSpotCorrected(const QleMProps& properties, const QleModPtr& model, const QleMYTS& targetCurve,
						const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent);
		};

		class QleModelImpliedYtsFwdFwdCorrected : public YieldTermStructure {
			public:
				QleModelImpliedYtsFwdFwdCorrected(const QleMProps& properties, const QleModPtr& model, const QleMYTS& targetCurve,
						const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent);
		};

		class QleModelImpliedYtsSpotCorrected : public YieldTermStructure {
			public:
				QleModelImpliedYtsSpotCorrected(const QleMProps& properties, const QleModPtr& model, const QleMYTS& targetCurve,
						const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent);
		};

		class QleCrossAssetModelImpliedFxVolTermStructure : public BlackVolTermStructure {
			public:
				QleCrossAssetModelImpliedFxVolTermStructure(const QleMProps& properties, const QleModPtr& model,
						QuantLib::Size index, QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
						bool purelyTimeBased, bool permanent);
		};

		class QleCrossAssetModelImpliedEqVolTermStructure : public BlackVolTermStructure {
			public:
				QleCrossAssetModelImpliedEqVolTermStructure(const QleMProps& properties, const QleModPtr& model,
						QuantLib::Size index, QuantLib::BusinessDayConvention bdc, const QuantLib::DayCounter& dayCounter,
						bool purelyTimeBased, bool permanent);
		};

		QLE_MENGINE(QleAnalyticLgmSwaptionEngine, const QleModPtr& model, const QleMYTS& discountCurve)
		QLE_MENGINE(QleAnalyticLgmSwaptionEngineCam, const QleModPtr& model, QuantLib::Size ccy, const QleMYTS& discountCurve)
		QLE_MENGINE(QleAnalyticHwSwaptionEngine, const QleModPtr& model, const QleMYTS& discountCurve)
		QLE_MENGINE(QleAnalyticCcLgmFxOptionEngine, const QleModPtr& model, QuantLib::Size foreignCurrency)
		QLE_MENGINE(QleAnalyticXAssetLgmEquityOptionEngine, const QleModPtr& model, QuantLib::Size equityIdx, QuantLib::Size ccyIdx)
		QLE_MENGINE(QleCommoditySchwartzFutureOptionEngine, const QleModPtr& model)

		QLE_PARAM(QleInfDkConstantParametrization, const QuantLib::Currency& currency,
							const QuantLib::Handle<QuantLib::ZeroInflationTermStructure>& termStructure, QuantLib::Real alpha, QuantLib::Real kappa,
							const boost::shared_ptr<QuantLib::Index>& index, const std::string& name)
		QLE_PARAM(QleInfDkPiecewiseConstantParametrization, const QuantLib::Currency& currency,
							const QuantLib::Handle<QuantLib::ZeroInflationTermStructure>& termStructure,
							const std::vector<QuantLib::Real>& alphaTimes, const std::vector<QuantLib::Real>& alpha,
							const std::vector<QuantLib::Real>& kappaTimes, const std::vector<QuantLib::Real>& kappa,
							const boost::shared_ptr<QuantLib::Index>& index, const std::string& name)
		QLE_PARAM(QleCrLgm1fConstantParametrization, const QuantLib::Currency& currency,
							const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& termStructure, QuantLib::Real alpha, QuantLib::Real kappa,
							const std::string& name)
		QLE_PARAM(QleCrLgm1fPiecewiseConstantParametrization, const QuantLib::Currency& currency,
							const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& termStructure,
							const std::vector<QuantLib::Real>& alphaTimes, const std::vector<QuantLib::Real>& alpha,
							const std::vector<QuantLib::Real>& kappaTimes, const std::vector<QuantLib::Real>& kappa, const std::string& name)
		QLE_MODEL(QleCrCirpp, const QleParPtr& parametrization)
		QLE_MENGINE(QleAnalyticDkCpiCapFloorEngine, const QleModPtr& model, QuantLib::Size index, QuantLib::Real baseCPI)

		class QleDkImpliedZeroInflationTermStructure : public ZeroInflationTermStructure {
			public:
				QleDkImpliedZeroInflationTermStructure(const QleMProps& properties, const QleModPtr& model, QuantLib::Size index, bool permanent);
		};

		class QleDkImpliedYoYInflationTermStructure : public YoYInflationTermStructure {
			public:
				QleDkImpliedYoYInflationTermStructure(const QleMProps& properties, const QleModPtr& model, QuantLib::Size index, bool permanent);
		};

		QuantLib::Real qleCrCirppSurvivalProbability(const QleModPtr& model, QuantLib::Real t, QuantLib::Real maturity, QuantLib::Real y);
		QuantLib::Real qleCrCirppZeroBond(const QleModPtr& model, QuantLib::Real t, QuantLib::Real maturity, QuantLib::Real y);

#undef QLE_PARAM
#undef QLE_MODEL
#undef QLE_MENGINE

		QuantLib::Real qleNormalSabrVolatility(QuantLib::Real strike, QuantLib::Real forward, QuantLib::Real expiryTime,
				QuantLib::Real alpha, QuantLib::Real nu, QuantLib::Real rho);
		QuantLib::Real qleNormalSabrAlphaFromAtmVol(QuantLib::Real forward, QuantLib::Real expiryTime, QuantLib::Real atmVol,
				QuantLib::Real nu, QuantLib::Real rho);
		QuantLib::Real qleNormalFreeBoundarySabrPrice(QuantLib::Real strike, QuantLib::Real forward, QuantLib::Real expiryTime,
				QuantLib::Real alpha, QuantLib::Real nu, QuantLib::Real rho);
		QuantLib::Real qleNormalFreeBoundarySabrVolatility(QuantLib::Real strike, QuantLib::Real forward, QuantLib::Real expiryTime,
				QuantLib::Real alpha, QuantLib::Real nu, QuantLib::Real rho);
		QuantLib::Real qleExactBachelierImpliedVolatility(QuantLib::Option::Type optionType, QuantLib::Real strike,
				QuantLib::Real forward, QuantLib::Real tte, QuantLib::Real bachelierPrice, QuantLib::Real discount);
		QuantLib::Matrix qleTransitionMatrixGenerator(const QuantLib::Matrix& transitionMatrix, QuantLib::Real horizon);
		QuantLib::Matrix qleSanitiseTransitionMatrix(const QuantLib::Matrix& transitionMatrix);
		bool qleCheckTransitionMatrix(const QuantLib::Matrix& transitionMatrix);
		bool qleCheckGeneratorMatrix(const QuantLib::Matrix& generatorMatrix);

		std::vector<QuantLib::Real> qleLgmParametrizationZeta(const QleParPtr& parametrization, const std::vector<QuantLib::Real>& times);
		std::vector<QuantLib::Real> qleLgmParametrizationH(const QleParPtr& parametrization, const std::vector<QuantLib::Real>& times);
		std::vector<QuantLib::Real> qleFxBsParametrizationVariance(const QleParPtr& parametrization, const std::vector<QuantLib::Real>& times);
		QuantLib::Real qleLgmNumeraire(const QleModPtr& model, QuantLib::Real t, QuantLib::Real x);
		QuantLib::Real qleLgmDiscountBond(const QleModPtr& model, QuantLib::Real t, QuantLib::Real maturity, QuantLib::Real x);
		long qleCrossAssetModelDimension(const QleModPtr& model);
		QuantLib::Real qleCrossAssetModelCorrelationAsset(const QleModPtr& model, long s, QuantLib::Size i, long t,
				QuantLib::Size j, QuantLib::Size iOffset, QuantLib::Size jOffset);
		QuantLib::Matrix qleCrossAssetModelCorrelation(const QleModPtr& model);
		std::vector<QuantLib::Real> qleLgmCalibrateVolatilities(const QleModPtr& model, 
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleLgmCalibrateVolatilitiesIterative(const QleModPtr& model, 
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleLgmCalibrateReversions(const QleModPtr& model, 
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleLgmCalibrateReversionsIterative(const QleModPtr& model, 
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateIrLgm1fVolatilitiesIterative(const QleModPtr& model, long ccy,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateIrLgm1fReversionsIterative(const QleModPtr& model, long ccy,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateIrLgm1fGlobal(const QleModPtr& model, long ccy,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateIrHwVolatilitiesIterativeStatisticalWithRiskNeutralVolatility(const QleModPtr& model, long ccy,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateIrQGVolatilitiesIterativeStatisticalWithRiskNeutralVolatility(const QleModPtr& model, long ccy,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateBsVolatilitiesIterative(const QleModPtr& model, QuantExt::CrossAssetModel::AssetType assetType, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateBsVolatilitiesGlobal(const QleModPtr& model, QuantExt::CrossAssetModel::AssetType assetType, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateInfDkVolatilitiesIterative(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateInfDkReversionsIterative(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateInfDkVolatilitiesGlobal(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateInfDkReversionsGlobal(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateCrLgm1fVolatilitiesIterative(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateCrLgm1fReversionsIterative(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);

		class QleFxEqOptionHelper : public BlackCalibrationHelper {
			public:
				QleFxEqOptionHelper(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Date& exerciseDate, QuantLib::Real strike, const QuantLib::Handle<QuantLib::Quote>& spot,
						const QuantLib::Handle<QuantLib::Quote>& volatility, const QuantLib::Handle<QuantLib::YieldTermStructure>& domesticYield,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& foreignYield, bool permanent);
		};

		class QleCdsOptionHelper : public BlackCalibrationHelper {
			public:
				QleCdsOptionHelper(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Date& exerciseDate, const QuantLib::Handle<QuantLib::Quote>& volatility,
						QuantLib::Protection::Side side, const boost::shared_ptr<QuantLib::Schedule>& schedule,
						QuantLib::BusinessDayConvention paymentConvention, const QuantLib::DayCounter& dayCounter,
						const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& probability, QuantLib::Real recoveryRate,
						const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve, QuantLib::Real strike, bool permanent);
		};

		class QleCpiCapFloorHelper : public BlackCalibrationHelper {
			public:
				QleCpiCapFloorHelper(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						QuantLib::Option::Type optionType, QuantLib::Real baseCPI, const QuantLib::Date& maturity,
						const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention convention, QuantLib::Real strike,
						const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Period& observationLag,
						QuantLib::Real marketPremium, bool permanent);
		};

		class QleFutureOptionHelper : public BlackCalibrationHelper {
			public:
				QleFutureOptionHelper(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						const QuantLib::Date& exerciseDate, QuantLib::Real strike,
						const QuantLib::Handle<QuantExt::PriceTermStructure>& priceCurve,
						const QuantLib::Handle<QuantLib::Quote>& volatility, bool permanent);
		};

		QuantLib::Real qleCalibrationHelperMarketValue(const boost::shared_ptr<QuantLib::BlackCalibrationHelper>& helper);
		QuantLib::Real qleCalibrationHelperModelValue(const boost::shared_ptr<QuantLib::BlackCalibrationHelper>& helper);
		QuantLib::Real qleCalibrationHelperCalibrationError(const boost::shared_ptr<QuantLib::BlackCalibrationHelper>& helper);

		std::vector<QuantLib::Real> qleLinkableCalibratedModelCalibrate(const QleModPtr& model,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights);
		QuantLib::Real qleLinkableCalibratedModelValue(const QleModPtr& model, const std::vector<QuantLib::Real>& params,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers);
		QuantLib::Real qleLinkableCalibratedModelEndCriteria(const QleModPtr& model);


		class QleNormalSabrSmileSection : public SmileSection {
			public:
				QleNormalSabrSmileSection(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
						QuantLib::Real timeToExpiry, QuantLib::Real forward, const std::vector<QuantLib::Real>& sabrParameters, bool permanent);
		};

		bool qleCarrMadanArbitrageFree(const std::vector<QuantLib::Real>& strikes, QuantLib::Real forward, const std::vector<QuantLib::Real>& callPrices,
				QuantLib::VolatilityType volType, QuantLib::Real shift);
		std::string qleCarrMadanArbitrage(const std::vector<QuantLib::Real>& strikes, QuantLib::Real forward, const std::vector<QuantLib::Real>& callPrices,
				QuantLib::VolatilityType volType, QuantLib::Real shift);
		std::vector<QuantLib::Real> qleCarrMadanDensity(const std::vector<QuantLib::Real>& strikes, QuantLib::Real forward, const std::vector<QuantLib::Real>& callPrices,
				QuantLib::VolatilityType volType, QuantLib::Real shift);
		bool qleCarrMadanSurfaceArbitrageFree(const std::vector<QuantLib::Real>& times, const std::vector<QuantLib::Real>& moneyness,
				QuantLib::Real spot, const std::vector<QuantLib::Real>& forwards, const std::vector<std::vector<QuantLib::Real> >& callPrices,
				QuantLib::VolatilityType volType, QuantLib::Real shift);
		std::string qleCarrMadanSurfaceArbitrage(const std::vector<QuantLib::Real>& times, const std::vector<QuantLib::Real>& moneyness,
				QuantLib::Real spot, const std::vector<QuantLib::Real>& forwards, const std::vector<std::vector<QuantLib::Real> >& callPrices,
				QuantLib::VolatilityType volType, QuantLib::Real shift);
		std::vector<QuantLib::Real> qleKLSSabrCallPrices(QuantLib::Real alpha, QuantLib::Real beta, QuantLib::Real nu, QuantLib::Real rho,
				QuantLib::Real forward, QuantLib::Real expiryTime, QuantLib::Real displacement, QuantLib::Size zSteps, QuantLib::Size tSteps,
				QuantLib::Real nStdDev, const std::vector<QuantLib::Real>& strikes);

}

#endif
