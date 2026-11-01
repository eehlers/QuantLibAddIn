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

#include <qlo/qle/models.hpp>

#include <qle/models/fxbsmodel.hpp>
#include <qle/models/hwpiecewiseparametrization.hpp>
#include <qle/models/hwpiecewisestatisticalparametrization.hpp>
#include <qle/models/modelimpliedyieldtermstructure.hpp>
#include <qle/models/crossassetmodelimpliedfxvoltermstructure.hpp>
#include <qle/models/crossassetmodelimpliedeqvoltermstructure.hpp>
#include <qle/models/commodityschwartzconstantparametrization.hpp>
#include <qle/models/commodityschwartzpiecewiseconstantparametrization.hpp>
#include <qle/models/commodityschwartzmodel.hpp>
#include <qle/models/cirppconstantparametrization.hpp>
#include <qle/models/cirppconstantfellerparametrization.hpp>
#include <qle/models/crossassetmodel.hpp>
#include <qle/models/eqbsconstantparametrization.hpp>
#include <qle/models/eqbspiecewiseconstantparametrization.hpp>
#include <qle/models/exactbachelierimpliedvolatility.hpp>
#include <qle/models/fxbsconstantparametrization.hpp>
#include <qle/models/fxbspiecewiseconstantparametrization.hpp>
#include <qle/models/hwconstantparametrization.hpp>
#include <qle/models/hwmodel.hpp>
#include <qle/models/irlgm1fconstantparametrization.hpp>
#include <qle/models/irlgm1fpiecewiseconstantparametrization.hpp>
#include <qle/models/irlgm1fpiecewiselinearparametrization.hpp>
#include <qle/models/lgm.hpp>
#include <qle/models/infdkparametrization.hpp>
#include <qle/models/crlgm1fparametrization.hpp>
#include <qle/models/crcirpp.hpp>
#include <qle/models/dkimpliedzeroinflationtermstructure.hpp>
#include <qle/models/dkimpliedyoyinflationtermstructure.hpp>
#include <qle/pricingengines/analyticdkcpicapfloorengine.hpp>
#include <qle/models/fxeqoptionhelper.hpp>
#include <qle/models/cdsoptionhelper.hpp>
#include <qle/models/cpicapfloorhelper.hpp>
#include <qle/models/futureoptionhelper.hpp>
#include <ql/indexes/inflationindex.hpp>
#include <ql/math/optimization/constraint.hpp>
#include <qle/models/lgmimpliedyieldtermstructure.hpp>
#include <qle/models/normalsabr.hpp>
#include <qle/models/transitionmatrix.hpp>
#include <qle/pricingengines/analyticcclgmfxoptionengine.hpp>
#include <qle/pricingengines/analytichwswaptionengine.hpp>
#include <qle/pricingengines/analyticlgmswaptionengine.hpp>
#include <qle/pricingengines/analyticxassetlgmeqoptionengine.hpp>
#include <qle/pricingengines/commodityschwartzfutureoptionengine.hpp>
#include <qle/models/normalsabr.hpp>
#include <qle/models/normalsabrsmilesection.hpp>
#include <qle/models/carrmadanarbitragecheck.hpp>
#include <qle/models/kienitzlawsonswaynesabrpdedensity.hpp>

namespace QuantLibAddin {

		namespace {
				QuantLib::Array qleArr(const std::vector<QuantLib::Real>& v) {
						return QuantLib::Array(v.begin(), v.end());
				}

				template <class T, class S>
				boost::shared_ptr<T> qleCast(const boost::shared_ptr<S>& p, const char* what) {
						boost::shared_ptr<T> r = boost::dynamic_pointer_cast<T>(p);
						QL_REQUIRE(r, "object is not a " << what);
						return r;
				}
		}

#define QLE_PSET(EXPR) \
		: Parametrization(properties, permanent) { \
				libraryObject_ = boost::shared_ptr<QuantExt::Parametrization>(EXPR); \
		}
#define QLE_MSET(EXPR) \
		: LinkableCalibratedModel(properties, permanent) { \
				libraryObject_ = boost::shared_ptr<QuantExt::LinkableCalibratedModel>(EXPR); \
		}
#define QLE_ESET(EXPR) \
		: PricingEngine(properties, permanent) { \
				libraryObject_ = boost::shared_ptr<QuantLib::PricingEngine>(EXPR); \
		}

		QleIrLgm1fConstantParametrization::QleIrLgm1fConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMYTS& termStructure, QuantLib::Real alpha, QuantLib::Real kappa,
				bool permanent)
		QLE_PSET(new QuantExt::IrLgm1fConstantParametrization(currency, termStructure, alpha, kappa))

		QleIrLgm1fPiecewiseConstantParametrization::QleIrLgm1fPiecewiseConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMYTS& termStructure, const std::vector<QuantLib::Real>& alphaTimes,
				const std::vector<QuantLib::Real>& alpha, const std::vector<QuantLib::Real>& kappaTimes, const std::vector<QuantLib::Real>& kappa, bool permanent)
		QLE_PSET(new QuantExt::IrLgm1fPiecewiseConstantParametrization(currency, termStructure, qleArr(alphaTimes), qleArr(alpha), qleArr(kappaTimes), qleArr(kappa)))

		QleIrLgm1fPiecewiseLinearParametrization::QleIrLgm1fPiecewiseLinearParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMYTS& termStructure, const std::vector<QuantLib::Real>& alphaTimes,
				const std::vector<QuantLib::Real>& alpha, const std::vector<QuantLib::Real>& hTimes, const std::vector<QuantLib::Real>& h, bool permanent)
		QLE_PSET(new QuantExt::IrLgm1fPiecewiseLinearParametrization(currency, termStructure, qleArr(alphaTimes), qleArr(alpha), qleArr(hTimes), qleArr(h)))

		QleFxBsConstantParametrization::QleFxBsConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMQ& fxSpotToday, QuantLib::Real sigma, bool permanent)
		QLE_PSET(new QuantExt::FxBsConstantParametrization(currency, fxSpotToday, sigma))

		QleFxBsPiecewiseConstantParametrization::QleFxBsPiecewiseConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMQ& fxSpotToday, const std::vector<QuantLib::Real>& times,
				const std::vector<QuantLib::Real>& sigma, bool permanent)
		QLE_PSET(new QuantExt::FxBsPiecewiseConstantParametrization(currency, fxSpotToday, qleArr(times), qleArr(sigma)))

		QleIrLgm1fPiecewiseConstantParametrizationDates::QleIrLgm1fPiecewiseConstantParametrizationDates(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMYTS& termStructure, const std::vector<QuantLib::Date>& alphaDates, const std::vector<QuantLib::Real>& alpha, const std::vector<QuantLib::Date>& kappaDates, const std::vector<QuantLib::Real>& kappa, bool permanent)
		QLE_PSET(new QuantExt::IrLgm1fPiecewiseConstantParametrization(currency, termStructure, alphaDates, qleArr(alpha), kappaDates, qleArr(kappa)))

		QleIrLgm1fPiecewiseLinearParametrizationDates::QleIrLgm1fPiecewiseLinearParametrizationDates(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMYTS& termStructure, const std::vector<QuantLib::Date>& alphaDates, const std::vector<QuantLib::Real>& alpha, const std::vector<QuantLib::Date>& hDates, const std::vector<QuantLib::Real>& h, bool permanent)
		QLE_PSET(new QuantExt::IrLgm1fPiecewiseLinearParametrization(currency, termStructure, alphaDates, qleArr(alpha), hDates, qleArr(h)))

		QleFxBsPiecewiseConstantParametrizationDates::QleFxBsPiecewiseConstantParametrizationDates(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMQ& fxSpotToday, const std::vector<QuantLib::Date>& dates, const std::vector<QuantLib::Real>& sigma, const QleMYTS& domesticTermStructure, bool permanent)
		QLE_PSET(new QuantExt::FxBsPiecewiseConstantParametrization(currency, fxSpotToday, dates, qleArr(sigma), domesticTermStructure))

		QleEqBsConstantParametrization::QleEqBsConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const std::string& eqName, const QleMQ& eqSpotToday, const QleMQ& fxSpotToday,
				QuantLib::Real sigma, const QleMYTS& eqIrCurveToday, const QleMYTS& eqDivYieldCurveToday, bool permanent)
		QLE_PSET(new QuantExt::EqBsConstantParametrization(currency, eqName, eqSpotToday, fxSpotToday, sigma, eqIrCurveToday,
				eqDivYieldCurveToday))

		QleEqBsPiecewiseConstantParametrization::QleEqBsPiecewiseConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const std::string& eqName, const QleMQ& eqSpotToday, const QleMQ& fxSpotToday,
				const std::vector<QuantLib::Real>& times, const std::vector<QuantLib::Real>& sigma, const QleMYTS& eqIrCurveToday,
				const QleMYTS& eqDivYieldCurveToday, bool permanent)
		QLE_PSET(new QuantExt::EqBsPiecewiseConstantParametrization(currency, eqName, eqSpotToday, fxSpotToday, qleArr(times),
				qleArr(sigma), eqIrCurveToday, eqDivYieldCurveToday))

		QleIrHwConstantParametrization::QleIrHwConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMYTS& termStructure, const QuantLib::Matrix& sigma,
				const std::vector<QuantLib::Real>& kappa, bool permanent)
		QLE_PSET(new QuantExt::IrHwConstantParametrization(currency, termStructure, sigma, qleArr(kappa)))

		QleCommoditySchwartzConstantParametrization::QleCommoditySchwartzConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const std::string& name,
				const QuantLib::Handle<QuantExt::PriceTermStructure>& priceCurve, const QleMQ& fxSpotToday, QuantLib::Real sigma,
				QuantLib::Real kappa, QuantLib::Real a, bool driftFreeState, bool permanent)
		QLE_PSET(new QuantExt::CommoditySchwartzConstantParametrization(currency, name, priceCurve, fxSpotToday, sigma, kappa, a,
				driftFreeState))

		QleCommoditySchwartzPiecewiseConstantParametrization::QleCommoditySchwartzPiecewiseConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const std::string& name,
				const QuantLib::Handle<QuantExt::PriceTermStructure>& priceCurve, const QleMQ& fxSpotToday, QuantLib::Real sigma,
				QuantLib::Real kappa, const std::vector<QuantLib::Real>& aTimes, const std::vector<QuantLib::Real>& a,
				bool driftFreeState, bool permanent)
		QLE_PSET(new QuantExt::CommoditySchwartzPiecewiseConstantParametrization(currency, name, priceCurve, fxSpotToday, sigma, kappa,
				QuantLib::Array(aTimes.begin(), aTimes.end()), QuantLib::Array(a.begin(), a.end()),
				boost::make_shared<QuantLib::NoConstraint>(), driftFreeState))

		QleIrCirppConstantWithFellerParametrization::QleIrCirppConstantWithFellerParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMYTS& termStructure, QuantLib::Real kappa, QuantLib::Real theta,
				QuantLib::Real sigma, QuantLib::Real y0, bool shifted, bool relaxed, QuantLib::Real fellerFactor,
				const std::string& name, bool permanent)
		QLE_PSET(new QuantExt::IrCirppConstantWithFellerParametrization(currency, termStructure, kappa, theta, sigma, y0,
				shifted, relaxed, fellerFactor, name))

		QleCrCirppConstantWithFellerParametrization::QleCrCirppConstantWithFellerParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& termStructure, QuantLib::Real kappa, QuantLib::Real theta,
				QuantLib::Real sigma, QuantLib::Real y0, bool shifted, bool relaxed, QuantLib::Real fellerFactor,
				const std::string& name, bool permanent)
		QLE_PSET(new QuantExt::CrCirppConstantWithFellerParametrization(currency, termStructure, kappa, theta, sigma, y0,
				shifted, relaxed, fellerFactor, name))

		namespace {
			std::vector<QuantLib::Matrix> qleHwSigmas(const QuantLib::Matrix& s, QuantLib::Size k) {
				QL_REQUIRE(k > 0 && s.rows() % k == 0, "sigma rows (" << s.rows() << ") must be a multiple of the number of intervals (" << k << ")");
				QuantLib::Size m = s.rows() / k;
				std::vector<QuantLib::Matrix> r;
				for (QuantLib::Size i = 0; i < k; ++i) {
					QuantLib::Matrix x(m, s.columns());
					for (QuantLib::Size a = 0; a < m; ++a)
						for (QuantLib::Size b = 0; b < s.columns(); ++b)
							x[a][b] = s[i * m + a][b];
					r.push_back(x);
				}
				return r;
			}
			std::vector<QuantLib::Array> qleHwRows(const QuantLib::Matrix& s) {
				std::vector<QuantLib::Array> r;
				for (QuantLib::Size i = 0; i < s.rows(); ++i)
					r.push_back(QuantLib::Array(s.row_begin(i), s.row_end(i)));
				return r;
			}
			std::vector<QuantLib::Array> qleHwSplit(const std::vector<QuantLib::Real>& v, const std::vector<QuantLib::Size>& sizes) {
				std::vector<QuantLib::Array> r;
				QuantLib::Size p = 0;
				for (QuantLib::Size n : sizes) {
					QL_REQUIRE(p + n <= v.size(), "loading sizes exceed the number of loadings (" << v.size() << ")");
					r.push_back(QuantLib::Array(v.begin() + p, v.begin() + p + n));
					p += n;
				}
				QL_REQUIRE(p == v.size(), "loading sizes (sum " << p << ") inconsistent to the number of loadings (" << v.size() << ")");
				return r;
			}
		}

		QleIrHwPiecewiseParametrization::QleIrHwPiecewiseParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMYTS& termStructure, const std::vector<QuantLib::Real>& times,
				const QuantLib::Matrix& sigma, const QuantLib::Matrix& kappa, const std::string& name, bool permanent)
		QLE_PSET(new QuantExt::IrHwPiecewiseParametrization(currency, termStructure, qleArr(times),
				qleHwSigmas(sigma, kappa.rows()), qleHwRows(kappa), name))

		QleIrHwPiecewiseStatisticalParametrization::QleIrHwPiecewiseStatisticalParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMYTS& termStructure, const std::vector<QuantLib::Real>& times,
				const std::vector<QuantLib::Real>& sigma0, const std::vector<QuantLib::Real>& kappa,
				const std::vector<QuantLib::Real>& sigmaRatios, const std::vector<QuantLib::Size>& loadingSizes,
				const std::vector<QuantLib::Real>& loadings, const std::string& name, bool permanent)
		QLE_PSET(new QuantExt::IrHwPiecewiseStatisticalParametrization(currency, termStructure, qleArr(times), qleArr(sigma0),
				qleArr(kappa), qleArr(sigmaRatios), qleHwSplit(loadings, loadingSizes), name))

		QleIrCirppConstantParametrization::QleIrCirppConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QleMYTS& termStructure, QuantLib::Real kappa, QuantLib::Real theta,
				QuantLib::Real sigma, QuantLib::Real y0, bool shifted, bool permanent)
		QLE_PSET(new QuantExt::IrCirppConstantParametrization(currency, termStructure, kappa, theta, sigma, y0, shifted))

		QleLinearGaussMarkovModel::QleLinearGaussMarkovModel(const QleMProps& properties, const QleParPtr& parametrization,
				bool permanent)
		QLE_MSET(new QuantExt::LinearGaussMarkovModel(
				qleCast<QuantExt::IrLgm1fParametrization>(parametrization, "IR LGM1F parametrization")))

		QleFxBsModel::QleFxBsModel(const QleMProps& properties, const QleParPtr& parametrization, bool permanent)
		QLE_MSET(new QuantExt::FxBsModel(qleCast<QuantExt::FxBsParametrization>(parametrization, "FX BS parametrization")))

		QleHwModel::QleHwModel(const QleMProps& properties, const QleParPtr& parametrization, bool permanent)
		QLE_MSET(new QuantExt::HwModel(qleCast<QuantExt::IrHwParametrization>(parametrization, "IR HW parametrization")))

		QleCommoditySchwartzModel::QleCommoditySchwartzModel(const QleMProps& properties, const QleParPtr& parametrization,
				bool permanent)
		QLE_MSET(new QuantExt::CommoditySchwartzModel(
				qleCast<QuantExt::CommoditySchwartzParametrization>(parametrization, "commodity Schwartz parametrization")))

		QleCrossAssetModel::QleCrossAssetModel(const QleMProps& properties, const std::vector<QleParPtr>& parametrizations,
				const QuantLib::Matrix& correlation, bool permanent)
		QLE_MSET(new QuantExt::CrossAssetModel(parametrizations, correlation))

		QleLgmImpliedYieldTermStructure::QleLgmImpliedYieldTermStructure(const QleMProps& properties, const QleModPtr& model,
				const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::Extrapolator>(new QuantExt::LgmImpliedYieldTermStructure(
						QuantLib::Handle<QuantExt::LinearGaussMarkovModel>(
								qleCast<QuantExt::LinearGaussMarkovModel>(model, "LinearGaussMarkovModel")),
						dayCounter, purelyTimeBased));
		}

		QleLgmImpliedYtsFwdFwdCorrected::QleLgmImpliedYtsFwdFwdCorrected(const QleMProps& properties, const QleModPtr& model,
				const QleMYTS& targetCurve, const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::Extrapolator>(new QuantExt::LgmImpliedYtsFwdFwdCorrected(
						QuantLib::Handle<QuantExt::LinearGaussMarkovModel>(qleCast<QuantExt::LinearGaussMarkovModel>(model, "LinearGaussMarkovModel")),
						targetCurve, dayCounter, purelyTimeBased));
		}

		QleLgmImpliedYtsSpotCorrected::QleLgmImpliedYtsSpotCorrected(const QleMProps& properties, const QleModPtr& model,
				const QleMYTS& targetCurve, const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::Extrapolator>(new QuantExt::LgmImpliedYtsSpotCorrected(
						QuantLib::Handle<QuantExt::LinearGaussMarkovModel>(qleCast<QuantExt::LinearGaussMarkovModel>(model, "LinearGaussMarkovModel")),
						targetCurve, dayCounter, purelyTimeBased));
		}

		QleModelImpliedYtsFwdFwdCorrected::QleModelImpliedYtsFwdFwdCorrected(const QleMProps& properties, const QleModPtr& model,
				const QleMYTS& targetCurve, const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::Extrapolator>(new QuantExt::ModelImpliedYtsFwdFwdCorrected(
						QuantLib::Handle<QuantExt::IrModel>(qleCast<QuantExt::IrModel>(model, "IrModel")),
						targetCurve, dayCounter, purelyTimeBased));
		}

		QleModelImpliedYtsSpotCorrected::QleModelImpliedYtsSpotCorrected(const QleMProps& properties, const QleModPtr& model,
				const QleMYTS& targetCurve, const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent)
		: YieldTermStructure(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::Extrapolator>(new QuantExt::ModelImpliedYtsSpotCorrected(
						QuantLib::Handle<QuantExt::IrModel>(qleCast<QuantExt::IrModel>(model, "IrModel")),
						targetCurve, dayCounter, purelyTimeBased));
		}

		QleCrossAssetModelImpliedFxVolTermStructure::QleCrossAssetModelImpliedFxVolTermStructure(const QleMProps& properties,
				const QleModPtr& model, QuantLib::Size index, QuantLib::BusinessDayConvention bdc,
				const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::Extrapolator>(new QuantExt::CrossAssetModelImpliedFxVolTermStructure(
						QuantLib::Handle<QuantExt::CrossAssetModel>(qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel")),
						index, bdc, dayCounter, purelyTimeBased));
		}

		QleCrossAssetModelImpliedEqVolTermStructure::QleCrossAssetModelImpliedEqVolTermStructure(const QleMProps& properties,
				const QleModPtr& model, QuantLib::Size index, QuantLib::BusinessDayConvention bdc,
				const QuantLib::DayCounter& dayCounter, bool purelyTimeBased, bool permanent)
		: BlackVolTermStructure(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::Extrapolator>(new QuantExt::CrossAssetModelImpliedEqVolTermStructure(
						QuantLib::Handle<QuantExt::CrossAssetModel>(qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel")),
						index, bdc, dayCounter, purelyTimeBased));
		}

		QleAnalyticLgmSwaptionEngine::QleAnalyticLgmSwaptionEngine(const QleMProps& properties, const QleModPtr& model,
				const QleMYTS& discountCurve, bool permanent)
		QLE_ESET(new QuantExt::AnalyticLgmSwaptionEngine(QuantLib::Handle<QuantExt::LinearGaussMarkovModel>(
				qleCast<QuantExt::LinearGaussMarkovModel>(model, "LinearGaussMarkovModel")), discountCurve))

		QleAnalyticLgmSwaptionEngineCam::QleAnalyticLgmSwaptionEngineCam(const QleMProps& properties, const QleModPtr& model,
				QuantLib::Size ccy, const QleMYTS& discountCurve, bool permanent)
		QLE_ESET(new QuantExt::AnalyticLgmSwaptionEngine(QuantLib::Handle<QuantExt::CrossAssetModel>(
				qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel")), ccy, discountCurve))

		QleAnalyticHwSwaptionEngine::QleAnalyticHwSwaptionEngine(const QleMProps& properties, const QleModPtr& model,
				const QleMYTS& discountCurve, bool permanent)
		QLE_ESET(new QuantExt::AnalyticHwSwaptionEngine(QuantLib::Handle<QuantExt::HwModel>(
				qleCast<QuantExt::HwModel>(model, "HwModel")), discountCurve))

		QleAnalyticCcLgmFxOptionEngine::QleAnalyticCcLgmFxOptionEngine(const QleMProps& properties, const QleModPtr& model,
				QuantLib::Size foreignCurrency, bool permanent)
		QLE_ESET(new QuantExt::AnalyticCcLgmFxOptionEngine(QuantLib::Handle<QuantExt::CrossAssetModel>(
				qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel")), foreignCurrency))

		QleAnalyticXAssetLgmEquityOptionEngine::QleAnalyticXAssetLgmEquityOptionEngine(const QleMProps& properties,
				const QleModPtr& model, QuantLib::Size equityIdx, QuantLib::Size ccyIdx, bool permanent)
		QLE_ESET(new QuantExt::AnalyticXAssetLgmEquityOptionEngine(QuantLib::Handle<QuantExt::CrossAssetModel>(
				qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel")), equityIdx, ccyIdx))

		QleCommoditySchwartzFutureOptionEngine::QleCommoditySchwartzFutureOptionEngine(const QleMProps& properties,
				const QleModPtr& model, bool permanent)
		QLE_ESET(new QuantExt::CommoditySchwartzFutureOptionEngine(
				qleCast<QuantExt::CommoditySchwartzModel>(model, "CommoditySchwartzModel")))

		QuantLib::Real qleNormalSabrVolatility(QuantLib::Real strike, QuantLib::Real forward, QuantLib::Real expiryTime,
				QuantLib::Real alpha, QuantLib::Real nu, QuantLib::Real rho) {
				return QuantExt::normalSabrVolatility(strike, forward, expiryTime, alpha, nu, rho);
		}

		QuantLib::Real qleNormalSabrAlphaFromAtmVol(QuantLib::Real forward, QuantLib::Real expiryTime, QuantLib::Real atmVol,
				QuantLib::Real nu, QuantLib::Real rho) {
				return QuantExt::normalSabrAlphaFromAtmVol(forward, expiryTime, atmVol, nu, rho);
		}

		QuantLib::Real qleNormalFreeBoundarySabrPrice(QuantLib::Real strike, QuantLib::Real forward, QuantLib::Real expiryTime,
				QuantLib::Real alpha, QuantLib::Real nu, QuantLib::Real rho) {
				return QuantExt::normalFreeBoundarySabrPrice(strike, forward, expiryTime, alpha, nu, rho);
		}

		QuantLib::Real qleNormalFreeBoundarySabrVolatility(QuantLib::Real strike, QuantLib::Real forward, QuantLib::Real expiryTime,
				QuantLib::Real alpha, QuantLib::Real nu, QuantLib::Real rho) {
				return QuantExt::normalFreeBoundarySabrVolatility(strike, forward, expiryTime, alpha, nu, rho);
		}

		QuantLib::Real qleExactBachelierImpliedVolatility(QuantLib::Option::Type optionType, QuantLib::Real strike,
				QuantLib::Real forward, QuantLib::Real tte, QuantLib::Real bachelierPrice, QuantLib::Real discount) {
				return QuantExt::exactBachelierImpliedVolatility(optionType, strike, forward, tte, bachelierPrice, discount);
		}

		QuantLib::Matrix qleTransitionMatrixGenerator(const QuantLib::Matrix& transitionMatrix, QuantLib::Real horizon) {
				return QuantExt::generator(transitionMatrix, horizon);
		}

		QuantLib::Matrix qleSanitiseTransitionMatrix(const QuantLib::Matrix& transitionMatrix) {
				QuantLib::Matrix m(transitionMatrix);
				QuantExt::sanitiseTransitionMatrix(m);
				return m;
		}

		bool qleCheckTransitionMatrix(const QuantLib::Matrix& transitionMatrix) {
				QuantExt::checkTransitionMatrix(transitionMatrix);
				return true;
		}

		bool qleCheckGeneratorMatrix(const QuantLib::Matrix& generatorMatrix) {
				QuantExt::checkGeneratorMatrix(generatorMatrix);
				return true;
		}

		std::vector<QuantLib::Real> qleLgmParametrizationZeta(const QleParPtr& parametrization, const std::vector<QuantLib::Real>& times) {
				boost::shared_ptr<QuantExt::IrLgm1fParametrization> p =
						qleCast<QuantExt::IrLgm1fParametrization>(parametrization, "IR LGM1F parametrization");
				std::vector<QuantLib::Real> r;
				for (QuantLib::Size i = 0; i < times.size(); ++i)
						r.push_back(p->zeta(times[i]));
				return r;
		}

		std::vector<QuantLib::Real> qleLgmParametrizationH(const QleParPtr& parametrization, const std::vector<QuantLib::Real>& times) {
				boost::shared_ptr<QuantExt::IrLgm1fParametrization> p =
						qleCast<QuantExt::IrLgm1fParametrization>(parametrization, "IR LGM1F parametrization");
				std::vector<QuantLib::Real> r;
				for (QuantLib::Size i = 0; i < times.size(); ++i)
						r.push_back(p->H(times[i]));
				return r;
		}

		std::vector<QuantLib::Real> qleFxBsParametrizationVariance(const QleParPtr& parametrization, const std::vector<QuantLib::Real>& times) {
				boost::shared_ptr<QuantExt::FxBsParametrization> p =
						qleCast<QuantExt::FxBsParametrization>(parametrization, "FX Black-Scholes parametrization");
				std::vector<QuantLib::Real> r;
				for (QuantLib::Size i = 0; i < times.size(); ++i)
						r.push_back(p->variance(times[i]));
				return r;
		}

		QuantLib::Real qleLgmNumeraire(const QleModPtr& model, QuantLib::Real t, QuantLib::Real x) {
				return qleCast<QuantExt::LinearGaussMarkovModel>(model, "LinearGaussMarkovModel")->numeraire(t, x);
		}

		QuantLib::Real qleLgmDiscountBond(const QleModPtr& model, QuantLib::Real t, QuantLib::Real maturity, QuantLib::Real x) {
				return qleCast<QuantExt::LinearGaussMarkovModel>(model, "LinearGaussMarkovModel")->discountBond(t, maturity, x);
		}

		long qleCrossAssetModelDimension(const QleModPtr& model) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel")->dimension());
		}

		QuantLib::Real qleCrossAssetModelCorrelationAsset(const QleModPtr& model, long s, QuantLib::Size i, long t,
				QuantLib::Size j, QuantLib::Size iOffset, QuantLib::Size jOffset) {
				QL_REQUIRE(s >= 0 && s <= 5 && t >= 0 && t <= 5, "asset type must be between 0 and 5");
				return qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel")
						->correlation(static_cast<QuantExt::CrossAssetModel::AssetType>(s), i,
													static_cast<QuantExt::CrossAssetModel::AssetType>(t), j, iOffset, jOffset);
		}

		namespace {
				std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> > qlePrepHelpers(
						const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
						const boost::shared_ptr<QuantLib::PricingEngine>& engine, const std::vector<QuantLib::Real>& weights) {
						QL_REQUIRE(!helpers.empty(), "no calibration helpers given");
						QL_REQUIRE(weights.empty() || weights.size() == helpers.size(), "Weights (" << weights.size()
								<< ") must be empty or have one entry per helper (" << helpers.size() << ")");
						for (QuantLib::Size i = 0; i < helpers.size(); ++i)
								helpers[i]->setPricingEngine(engine);
						return helpers;
				}
				std::vector<QuantLib::Real> qleParams(const QuantExt::LinkableCalibratedModel& m) {
						QuantLib::Array a = m.params();
						return std::vector<QuantLib::Real>(a.begin(), a.end());
				}
		}

		std::vector<QuantLib::Real> qleLgmCalibrateVolatilities(const QleModPtr& model, 
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::LinearGaussMarkovModel> m = qleCast<QuantExt::LinearGaussMarkovModel>(model, "LinearGaussMarkovModel");
				m->calibrateVolatilities(qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleLgmCalibrateVolatilitiesIterative(const QleModPtr& model, 
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::LinearGaussMarkovModel> m = qleCast<QuantExt::LinearGaussMarkovModel>(model, "LinearGaussMarkovModel");
				m->calibrateVolatilitiesIterative(qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleLgmCalibrateReversions(const QleModPtr& model, 
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::LinearGaussMarkovModel> m = qleCast<QuantExt::LinearGaussMarkovModel>(model, "LinearGaussMarkovModel");
				m->calibrateReversions(qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleLgmCalibrateReversionsIterative(const QleModPtr& model, 
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::LinearGaussMarkovModel> m = qleCast<QuantExt::LinearGaussMarkovModel>(model, "LinearGaussMarkovModel");
				m->calibrateReversionsIterative(qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateIrLgm1fVolatilitiesIterative(const QleModPtr& model, long ccy,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateIrLgm1fVolatilitiesIterative(static_cast<QuantLib::Size>(ccy), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateIrLgm1fReversionsIterative(const QleModPtr& model, long ccy,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateIrLgm1fReversionsIterative(static_cast<QuantLib::Size>(ccy), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateIrLgm1fGlobal(const QleModPtr& model, long ccy,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateIrLgm1fGlobal(static_cast<QuantLib::Size>(ccy), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateIrHwVolatilitiesIterativeStatisticalWithRiskNeutralVolatility(const QleModPtr& model, long ccy,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateIrHwVolatilitiesIterativeStatisticalWithRiskNeutralVolatility(static_cast<QuantLib::Size>(ccy), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateIrQGVolatilitiesIterativeStatisticalWithRiskNeutralVolatility(const QleModPtr& model, long ccy,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateIrQGVolatilitiesIterativeStatisticalWithRiskNeutralVolatility(static_cast<QuantLib::Size>(ccy), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateBsVolatilitiesIterative(const QleModPtr& model, QuantExt::CrossAssetModel::AssetType assetType, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateBsVolatilitiesIterative(assetType, static_cast<QuantLib::Size>(index), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateBsVolatilitiesGlobal(const QleModPtr& model, QuantExt::CrossAssetModel::AssetType assetType, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateBsVolatilitiesGlobal(assetType, static_cast<QuantLib::Size>(index), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateInfDkVolatilitiesIterative(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateInfDkVolatilitiesIterative(static_cast<QuantLib::Size>(index), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateInfDkReversionsIterative(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateInfDkReversionsIterative(static_cast<QuantLib::Size>(index), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateInfDkVolatilitiesGlobal(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateInfDkVolatilitiesGlobal(static_cast<QuantLib::Size>(index), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateInfDkReversionsGlobal(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateInfDkReversionsGlobal(static_cast<QuantLib::Size>(index), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateCrLgm1fVolatilitiesIterative(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateCrLgm1fVolatilitiesIterative(static_cast<QuantLib::Size>(index), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCalibrateCrLgm1fReversionsIterative(const QleModPtr& model, long index,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				boost::shared_ptr<QuantExt::CrossAssetModel> m = qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel");
				m->calibrateCrLgm1fReversionsIterative(static_cast<QuantLib::Size>(index), qlePrepHelpers(helpers, engine, weights), *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*m);
		}

		QuantLib::Matrix qleCrossAssetModelCorrelation(const QleModPtr& model) {
				return qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel")->correlation();
		}

		QleFxEqOptionHelper::QleFxEqOptionHelper(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
				const QuantLib::Date& exerciseDate, QuantLib::Real strike, const QuantLib::Handle<QuantLib::Quote>& spot,
				const QuantLib::Handle<QuantLib::Quote>& volatility, const QuantLib::Handle<QuantLib::YieldTermStructure>& domesticYield,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& foreignYield, bool permanent)
		: BlackCalibrationHelper(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::BlackCalibrationHelper>(
						new QuantExt::FxEqOptionHelper(exerciseDate, strike, spot, volatility, domesticYield, foreignYield));
		}

		QleCdsOptionHelper::QleCdsOptionHelper(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
				const QuantLib::Date& exerciseDate, const QuantLib::Handle<QuantLib::Quote>& volatility,
				QuantLib::Protection::Side side, const boost::shared_ptr<QuantLib::Schedule>& schedule,
				QuantLib::BusinessDayConvention paymentConvention, const QuantLib::DayCounter& dayCounter,
				const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& probability, QuantLib::Real recoveryRate,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve, QuantLib::Real strike, bool permanent)
		: BlackCalibrationHelper(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::BlackCalibrationHelper>(
						new QuantExt::CdsOptionHelper(exerciseDate, volatility, side, *schedule, paymentConvention, dayCounter,
								probability, recoveryRate, discountCurve, discountCurve, strike));
		}

		QleCpiCapFloorHelper::QleCpiCapFloorHelper(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
				QuantLib::Option::Type optionType, QuantLib::Real baseCPI, const QuantLib::Date& maturity,
				const QuantLib::Calendar& calendar, QuantLib::BusinessDayConvention convention, QuantLib::Real strike,
				const boost::shared_ptr<QuantLib::Index>& index, const QuantLib::Period& observationLag,
				QuantLib::Real marketPremium, bool permanent)
		: BlackCalibrationHelper(properties, permanent) {
				boost::shared_ptr<QuantLib::ZeroInflationIndex> zi = boost::dynamic_pointer_cast<QuantLib::ZeroInflationIndex>(index);
				QL_REQUIRE(zi, "index is not a ZeroInflationIndex");
				libraryObject_ = boost::shared_ptr<QuantLib::BlackCalibrationHelper>(
						new QuantExt::CpiCapFloorHelper(optionType, baseCPI, maturity, calendar, convention, calendar, convention,
								strike, QuantLib::Handle<QuantLib::ZeroInflationIndex>(zi), observationLag, marketPremium));
		}

		QleFutureOptionHelper::QleFutureOptionHelper(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
				const QuantLib::Date& exerciseDate, QuantLib::Real strike,
				const QuantLib::Handle<QuantExt::PriceTermStructure>& priceCurve,
				const QuantLib::Handle<QuantLib::Quote>& volatility, bool permanent)
		: BlackCalibrationHelper(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::BlackCalibrationHelper>(
						new QuantExt::FutureOptionHelper(exerciseDate, strike, priceCurve, volatility));
		}

		QuantLib::Real qleCalibrationHelperMarketValue(const boost::shared_ptr<QuantLib::BlackCalibrationHelper>& helper) {
				return helper->marketValue();
		}

		QuantLib::Real qleCalibrationHelperModelValue(const boost::shared_ptr<QuantLib::BlackCalibrationHelper>& helper) {
				return helper->modelValue();
		}

		QuantLib::Real qleCalibrationHelperCalibrationError(const boost::shared_ptr<QuantLib::BlackCalibrationHelper>& helper) {
				return helper->calibrationError();
		}

		std::vector<QuantLib::Real> qleLinkableCalibratedModelCalibrate(const QleModPtr& model,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers,
				const boost::shared_ptr<QuantLib::PricingEngine>& engine, const boost::shared_ptr<QuantLib::OptimizationMethod>& optimizer,
				const boost::shared_ptr<QuantLib::EndCriteria>& endCriteria, const std::vector<QuantLib::Real>& weights) {
				std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> > h = qlePrepHelpers(helpers, engine, weights);
				model->calibrate(h, *optimizer, *endCriteria, QuantLib::Constraint(), weights);
				return qleParams(*model);
		}

		QuantLib::Real qleLinkableCalibratedModelValue(const QleModPtr& model, const std::vector<QuantLib::Real>& params,
				const std::vector<boost::shared_ptr<QuantLib::BlackCalibrationHelper> >& helpers) {
				QuantLib::Array a(params.begin(), params.end());
				return model->value(a, helpers);
		}

		QuantLib::Real qleLinkableCalibratedModelEndCriteria(const QleModPtr& model) {
				return static_cast<QuantLib::Real>(model->endCriteria());
		}

		namespace {
				boost::shared_ptr<QuantLib::ZeroInflationIndex> qleZeroIndex(const boost::shared_ptr<QuantLib::Index>& index) {
						boost::shared_ptr<QuantLib::ZeroInflationIndex> zi = boost::dynamic_pointer_cast<QuantLib::ZeroInflationIndex>(index);
						QL_REQUIRE(zi, "index is not a ZeroInflationIndex");
						return zi;
				}
				QuantLib::Handle<QuantExt::CrossAssetModel> qleCamHandle(const QleModPtr& model) {
						return QuantLib::Handle<QuantExt::CrossAssetModel>(qleCast<QuantExt::CrossAssetModel>(model, "CrossAssetModel"));
				}
		}

		QleInfDkConstantParametrization::QleInfDkConstantParametrization(const QleMProps& properties, const QuantLib::Currency& currency,
				const QuantLib::Handle<QuantLib::ZeroInflationTermStructure>& termStructure, QuantLib::Real alpha, QuantLib::Real kappa,
				const boost::shared_ptr<QuantLib::Index>& index, const std::string& name, bool permanent)
		QLE_PSET(new QuantExt::InfDkConstantParametrization(currency, termStructure, alpha, kappa, qleZeroIndex(index), name))

		QleInfDkPiecewiseConstantParametrization::QleInfDkPiecewiseConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QuantLib::Handle<QuantLib::ZeroInflationTermStructure>& termStructure,
				const std::vector<QuantLib::Real>& alphaTimes, const std::vector<QuantLib::Real>& alpha,
				const std::vector<QuantLib::Real>& kappaTimes, const std::vector<QuantLib::Real>& kappa,
				const boost::shared_ptr<QuantLib::Index>& index, const std::string& name, bool permanent)
		QLE_PSET(new QuantExt::InfDkPiecewiseConstantParametrization(currency, termStructure, qleArr(alphaTimes), qleArr(alpha),
				qleArr(kappaTimes), qleArr(kappa), qleZeroIndex(index), name))

		QleCrLgm1fConstantParametrization::QleCrLgm1fConstantParametrization(const QleMProps& properties, const QuantLib::Currency& currency,
				const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& termStructure, QuantLib::Real alpha, QuantLib::Real kappa,
				const std::string& name, bool permanent)
		QLE_PSET(new QuantExt::CrLgm1fConstantParametrization(currency, termStructure, alpha, kappa, name))

		QleCrLgm1fPiecewiseConstantParametrization::QleCrLgm1fPiecewiseConstantParametrization(const QleMProps& properties,
				const QuantLib::Currency& currency, const QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>& termStructure,
				const std::vector<QuantLib::Real>& alphaTimes, const std::vector<QuantLib::Real>& alpha,
				const std::vector<QuantLib::Real>& kappaTimes, const std::vector<QuantLib::Real>& kappa, const std::string& name, bool permanent)
		QLE_PSET(new QuantExt::CrLgm1fPiecewiseConstantParametrization(currency, termStructure, qleArr(alphaTimes), qleArr(alpha),
				qleArr(kappaTimes), qleArr(kappa), name))

		QleCrCirpp::QleCrCirpp(const QleMProps& properties, const QleParPtr& parametrization, bool permanent)
		QLE_MSET(new QuantExt::CrCirpp(qleCast<QuantExt::CrCirppParametrization>(parametrization, "CR CIR++ parametrization")))

		QleAnalyticDkCpiCapFloorEngine::QleAnalyticDkCpiCapFloorEngine(const QleMProps& properties, const QleModPtr& model,
				QuantLib::Size index, QuantLib::Real baseCPI, bool permanent)
		QLE_ESET(new QuantExt::AnalyticDkCpiCapFloorEngine(qleCamHandle(model), index, baseCPI))

		QleDkImpliedZeroInflationTermStructure::QleDkImpliedZeroInflationTermStructure(const QleMProps& properties,
				const QleModPtr& model, QuantLib::Size index, bool permanent)
		: ZeroInflationTermStructure(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::Extrapolator>(new QuantExt::DkImpliedZeroInflationTermStructure(qleCamHandle(model), index));
		}

		QleDkImpliedYoYInflationTermStructure::QleDkImpliedYoYInflationTermStructure(const QleMProps& properties,
				const QleModPtr& model, QuantLib::Size index, bool permanent)
		: YoYInflationTermStructure(properties, permanent) {
				libraryObject_ = boost::shared_ptr<QuantLib::Extrapolator>(new QuantExt::DkImpliedYoYInflationTermStructure(qleCamHandle(model), index));
		}

		QuantLib::Real qleCrCirppSurvivalProbability(const QleModPtr& model, QuantLib::Real t, QuantLib::Real maturity, QuantLib::Real y) {
				return qleCast<QuantExt::CrCirpp>(model, "CrCirpp")->survivalProbability(t, maturity, y);
		}

		QuantLib::Real qleCrCirppZeroBond(const QleModPtr& model, QuantLib::Real t, QuantLib::Real maturity, QuantLib::Real y) {
				return qleCast<QuantExt::CrCirpp>(model, "CrCirpp")->zeroBond(t, maturity, y);
		}

		QleNormalSabrSmileSection::QleNormalSabrSmileSection(const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
				QuantLib::Real timeToExpiry, QuantLib::Real forward, const std::vector<QuantLib::Real>& sabrParameters, bool permanent)
		: SmileSection(properties, permanent) {
				QL_REQUIRE(sabrParameters.size() == 3, "normal SABR parameters alpha, nu, rho expected (got " << sabrParameters.size() << ")");
				libraryObject_ = boost::shared_ptr<QuantLib::SmileSection>(new QuantExt::NormalSabrSmileSection(timeToExpiry, forward, sabrParameters));
		}

		bool qleCarrMadanArbitrageFree(const std::vector<QuantLib::Real>& strikes, QuantLib::Real forward, const std::vector<QuantLib::Real>& callPrices,
				QuantLib::VolatilityType volType, QuantLib::Real shift) {
				return QuantExt::CarrMadanMarginalProbability(strikes, forward, callPrices, volType, shift).arbitrageFree();
		}

		std::string qleCarrMadanArbitrage(const std::vector<QuantLib::Real>& strikes, QuantLib::Real forward, const std::vector<QuantLib::Real>& callPrices,
				QuantLib::VolatilityType volType, QuantLib::Real shift) {
				return QuantExt::arbitrageAsString(QuantExt::CarrMadanMarginalProbability(strikes, forward, callPrices, volType, shift));
		}

		std::vector<QuantLib::Real> qleCarrMadanDensity(const std::vector<QuantLib::Real>& strikes, QuantLib::Real forward, const std::vector<QuantLib::Real>& callPrices,
				QuantLib::VolatilityType volType, QuantLib::Real shift) {
				return QuantExt::CarrMadanMarginalProbability(strikes, forward, callPrices, volType, shift).density();
		}

		bool qleCarrMadanSurfaceArbitrageFree(const std::vector<QuantLib::Real>& times, const std::vector<QuantLib::Real>& moneyness,
				QuantLib::Real spot, const std::vector<QuantLib::Real>& forwards, const std::vector<std::vector<QuantLib::Real> >& callPrices,
				QuantLib::VolatilityType volType, QuantLib::Real shift) {
				return QuantExt::CarrMadanSurface(times, moneyness, spot, forwards, callPrices, volType, shift).arbitrageFree();
		}

		std::string qleCarrMadanSurfaceArbitrage(const std::vector<QuantLib::Real>& times, const std::vector<QuantLib::Real>& moneyness,
				QuantLib::Real spot, const std::vector<QuantLib::Real>& forwards, const std::vector<std::vector<QuantLib::Real> >& callPrices,
				QuantLib::VolatilityType volType, QuantLib::Real shift) {
				return QuantExt::arbitrageAsString(QuantExt::CarrMadanSurface(times, moneyness, spot, forwards, callPrices, volType, shift));
		}

		std::vector<QuantLib::Real> qleKLSSabrCallPrices(QuantLib::Real alpha, QuantLib::Real beta, QuantLib::Real nu, QuantLib::Real rho,
				QuantLib::Real forward, QuantLib::Real expiryTime, QuantLib::Real displacement, QuantLib::Size zSteps, QuantLib::Size tSteps,
				QuantLib::Real nStdDev, const std::vector<QuantLib::Real>& strikes) {
				return QuantExt::KienitzLawsonSwayneSabrPdeDensity(alpha, beta, nu, rho, forward, expiryTime, displacement, zSteps, tSteps, nStdDev)
						.callPrices(strikes);
		}

}
