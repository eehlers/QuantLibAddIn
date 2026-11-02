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
#include <qlo/qle/inspectors.hpp>
#include <qle/cashflows/averageonindexedcouponpricer.hpp>
#include <qle/cashflows/overnightindexedcoupon.hpp>
#include <qle/indexes/bmaindexwrapper.hpp>
#include <qle/indexes/bondindex.hpp>
#include <qle/indexes/compoequityindex.hpp>
#include <qle/indexes/compositeindex.hpp>
#include <qle/indexes/equityindex.hpp>
#include <qle/indexes/fallbackiborindex.hpp>
#include <qle/indexes/fallbackovernightindex.hpp>
#include <qle/indexes/fxindex.hpp>
#include <qle/indexes/genericindex.hpp>
#include <qle/indexes/interpolatediborindex.hpp>
#include <qle/math/logquadraticinterpolation.hpp>
#include <qle/math/quadraticinterpolation.hpp>
#include <qle/models/commodityschwartzmodel.hpp>
#include <qle/models/crossassetmodel.hpp>
#include <qle/models/fxbsparametrization.hpp>
#include <qle/models/hwmodel.hpp>
#include <qle/models/irmodel.hpp>
#include <qle/models/lgm.hpp>
#include <qle/models/modelimpliedyieldtermstructure.hpp>
#include <qle/pricingengines/analyticcclgmfxoptionengine.hpp>
#include <qle/pricingengines/analytichwswaptionengine.hpp>
#include <qle/pricingengines/analyticlgmswaptionengine.hpp>
#include <qle/pricingengines/analyticxassetlgmeqoptionengine.hpp>
#include <qle/pricingengines/baroneadesiwhaleyengine.hpp>
#include <qle/pricingengines/crossccyswapengine.hpp>
#include <qle/pricingengines/depositengine.hpp>
#include <qle/pricingengines/discountingbondfutureengine.hpp>
#include <qle/pricingengines/discountingbondrepoengine.hpp>
#include <qle/pricingengines/discountingbondtrsengine.hpp>
#include <qle/pricingengines/discountingcommodityforwardengine.hpp>
#include <qle/pricingengines/discountingcurrencyswapengine.hpp>
#include <qle/pricingengines/discountingcurrencyswapenginedeltagamma.hpp>
#include <qle/pricingengines/discountingequityforwardengine.hpp>
#include <qle/pricingengines/discountingforwardbondengine.hpp>
#include <qle/pricingengines/discountingfxforwardengine.hpp>
#include <qle/pricingengines/discountingfxforwardenginedeltagamma.hpp>
#include <qle/pricingengines/discountingriskybondengine.hpp>
#include <qle/pricingengines/discountingswapenginedeltagamma.hpp>
#include <qle/pricingengines/paymentdiscountingengine.hpp>
#include <qle/quotes/exceptionquote.hpp>
#include <qle/quotes/logquote.hpp>
#include <qle/termstructures/averageoisratehelper.hpp>
#include <qle/termstructures/basistwoswaphelper.hpp>
#include <qle/termstructures/blackinvertedvoltermstructure.hpp>
#include <qle/termstructures/blackmonotonevarvoltermstructure.hpp>
#include <qle/termstructures/blackvolsurfacewithatm.hpp>
#include <qle/termstructures/bondyieldshiftedcurvetermstructure.hpp>
#include <qle/termstructures/brlcdiratehelper.hpp>
#include <qle/termstructures/crossccybasismtmresetswaphelper.hpp>
#include <qle/termstructures/crossccybasisswaphelper.hpp>
#include <qle/termstructures/crossccyfixfloatmtmresetswaphelper.hpp>
#include <qle/termstructures/crossccyfixfloatswaphelper.hpp>
#include <qle/termstructures/crosscurrencypricetermstructure.hpp>
#include <qle/termstructures/discountratiomodifiedcurve.hpp>
#include <qle/termstructures/flatcorrelation.hpp>
#include <qle/termstructures/iborfallbackcurve.hpp>
#include <qle/termstructures/implieddefaulttermstructure.hpp>
#include <qle/termstructures/impliedtermstructure.hpp>
#include <qle/termstructures/oisratehelper.hpp>
#include <qle/termstructures/pricetermstructureadapter.hpp>
#include <qle/termstructures/proxyoptionletvolatility.hpp>
#include <qle/termstructures/spreadedpricetermstructure.hpp>
#include <qle/termstructures/strippedyoyinflationoptionletvol.hpp>
#include <qle/termstructures/subperiodsswaphelper.hpp>
#include <qle/termstructures/swaptionvolconstantspread.hpp>
#include <qle/termstructures/tenorbasisswaphelper.hpp>
#include <qle/time/fxdategeneration.hpp>

#include <qle/indexes/dividendmanager.hpp>
#include <qle/models/irmodelcalibrationinfo.hpp>
#include <sstream>

namespace QuantLibAddin {

		namespace {
				template <class T, class S>
				boost::shared_ptr<T> qleCast(const boost::shared_ptr<S>& p, const char* what) {
						boost::shared_ptr<T> r = boost::dynamic_pointer_cast<T>(p);
						QL_REQUIRE(r, "object is not a " << what);
						return r;
				}
				template <class E>
				std::string qleToString(const E& e) {
						std::ostringstream s;
						s << e;
						return s.str();
				}
				std::vector<std::string> qleCodes(const std::vector<QuantLib::Currency>& c) {
						std::vector<std::string> r;
						for (const auto& x : c) r.push_back(x.code());
						return r;
				}
		}

	namespace {
		struct OicPricerAccess : QuantExt::OvernightIndexedCouponPricer {
			static bool hasCoupon(const QuantExt::OvernightIndexedCouponPricer& p) {
				return static_cast<const OicPricerAccess&>(p).coupon_ != nullptr;
			}
		};
		const boost::shared_ptr<QuantExt::OvernightIndexedCouponPricer>& checkOicPricer(
				const boost::shared_ptr<QuantExt::OvernightIndexedCouponPricer>& p) {
			QL_REQUIRE(OicPricerAccess::hasCoupon(*p), "OvernightIndexedCouponPricer is not attached to a coupon");
			return p;
		}
	}

		QuantLib::Real qleOvernightIndexedCouponPricerEffectiveSpread(const boost::shared_ptr<QuantLib::FloatingRateCouponPricer>& obj) {
				return checkOicPricer(qleCast<QuantExt::OvernightIndexedCouponPricer>(obj, "OvernightIndexedCouponPricer"))->effectiveSpread();
		}

		QuantLib::Real qleOvernightIndexedCouponPricerEffectiveIndexFixing(const boost::shared_ptr<QuantLib::FloatingRateCouponPricer>& obj) {
				return checkOicPricer(qleCast<QuantExt::OvernightIndexedCouponPricer>(obj, "OvernightIndexedCouponPricer"))->effectiveIndexFixing();
		}

		QuantLib::Date qleBMAIndexWrapperAdjustedFixingDate(const boost::shared_ptr<QuantLib::Index>& obj, const QuantLib::Date& fixingDate) {
				return qleCast<QuantExt::BMAIndexWrapper>(obj, "BMAIndexWrapper")->adjustedFixingDate(fixingDate);
		}

		QuantLib::Real qleBondFuturesIndexForecastFixing(const boost::shared_ptr<QuantExt::BondFuturesIndex>& obj, const QuantLib::Date& fixingDate) {
				return qleCast<QuantExt::BondFuturesIndex>(obj, "BondFuturesIndex")->forecastFixing(fixingDate);
		}

		std::string qleBondFuturesIndexFutureContract(const boost::shared_ptr<QuantExt::BondFuturesIndex>& obj) {
				return qleCast<QuantExt::BondFuturesIndex>(obj, "BondFuturesIndex")->futureContract();
		}

		QuantLib::Date qleBondFuturesIndexFutureExpiryDate(const boost::shared_ptr<QuantExt::BondFuturesIndex>& obj) {
				return qleCast<QuantExt::BondFuturesIndex>(obj, "BondFuturesIndex")->futureExpiryDate();
		}

		QuantLib::Real qleBondFuturesIndexConversionFactor(const boost::shared_ptr<QuantExt::BondFuturesIndex>& obj) {
				return qleCast<QuantExt::BondFuturesIndex>(obj, "BondFuturesIndex")->conversionFactor();
		}

		bool qleBondFuturesIndexDirty(const boost::shared_ptr<QuantExt::BondFuturesIndex>& obj) {
				return qleCast<QuantExt::BondFuturesIndex>(obj, "BondFuturesIndex")->dirty();
		}

		QuantLib::Real qleBondIndexForecastFixing(const boost::shared_ptr<QuantLib::Index>& obj, const QuantLib::Date& fixingDate) {
				return qleCast<QuantExt::BondIndex>(obj, "BondIndex")->forecastFixing(fixingDate);
		}

		std::string qleBondIndexSecurityName(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::BondIndex>(obj, "BondIndex")->securityName();
		}

		bool qleBondIndexDirty(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::BondIndex>(obj, "BondIndex")->dirty();
		}

		bool qleBondIndexRelative(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::BondIndex>(obj, "BondIndex")->relative();
		}

		bool qleBondIndexConditionalOnSurvival(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::BondIndex>(obj, "BondIndex")->conditionalOnSurvival();
		}

		QuantLib::Date qleBondIndexIssueDate(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::BondIndex>(obj, "BondIndex")->issueDate();
		}

		QuantLib::Real qleBondIndexPriceQuoteBaseValue(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::BondIndex>(obj, "BondIndex")->priceQuoteBaseValue();
		}

		std::vector<QuantLib::Real> qleCompositeIndexWeights(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::CompositeIndex>(obj, "CompositeIndex")->weights();
		}

		QuantLib::BusinessDayConvention qleConstantMaturityBondIndexConvention(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::ConstantMaturityBondIndex>(obj, "ConstantMaturityBondIndex")->convention();
		}

		bool qleConstantMaturityBondIndexEndOfMonth(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::ConstantMaturityBondIndex>(obj, "ConstantMaturityBondIndex")->endOfMonth();
		}

		QuantLib::Currency qleEquityIndex2Currency(const boost::shared_ptr<QuantExt::EquityIndex2>& obj) {
				return qleCast<QuantExt::EquityIndex2>(obj, "EquityIndex2")->currency();
		}

		std::string qleEquityIndex2FamilyName(const boost::shared_ptr<QuantExt::EquityIndex2>& obj) {
				return qleCast<QuantExt::EquityIndex2>(obj, "EquityIndex2")->familyName();
		}

		QuantLib::Real qleEquityIndex2ForecastFixing(const boost::shared_ptr<QuantExt::EquityIndex2>& obj, const QuantLib::Date& fixingDate) {
				return qleCast<QuantExt::EquityIndex2>(obj, "EquityIndex2")->forecastFixing(fixingDate);
		}

		QuantLib::Real qleFallbackOvernightIndexSpread(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::FallbackOvernightIndex>(obj, "FallbackOvernightIndex")->spread();
		}

		QuantLib::Date qleFallbackOvernightIndexSwitchDate(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::FallbackOvernightIndex>(obj, "FallbackOvernightIndex")->switchDate();
		}

		std::string qleFxIndexFamilyName(const boost::shared_ptr<QuantExt::FxIndex>& obj) {
				return qleCast<QuantExt::FxIndex>(obj, "FxIndex")->familyName();
		}

		long qleFxIndexFixingDays(const boost::shared_ptr<QuantExt::FxIndex>& obj) {
				return qleCast<QuantExt::FxIndex>(obj, "FxIndex")->fixingDays();
		}

		QuantLib::Date qleFxIndexFixingDate(const boost::shared_ptr<QuantExt::FxIndex>& obj, const QuantLib::Date& valueDate) {
				return qleCast<QuantExt::FxIndex>(obj, "FxIndex")->fixingDate(valueDate);
		}

		bool qleFxIndexUseQuote(const boost::shared_ptr<QuantExt::FxIndex>& obj) {
				return qleCast<QuantExt::FxIndex>(obj, "FxIndex")->useQuote();
		}

		QuantLib::Date qleFxIndexValueDate(const boost::shared_ptr<QuantExt::FxIndex>& obj, const QuantLib::Date& fixingDate) {
				return qleCast<QuantExt::FxIndex>(obj, "FxIndex")->valueDate(fixingDate);
		}

		QuantLib::Real qleFxIndexForecastFixing(const boost::shared_ptr<QuantExt::FxIndex>& obj, QuantLib::Time fixingTime) {
				return qleCast<QuantExt::FxIndex>(obj, "FxIndex")->forecastFixing(fixingTime);
		}

		QuantLib::Date qleGenericIndexExpiry(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::GenericIndex>(obj, "GenericIndex")->expiry();
		}

		long qleInterpolatedIborIndexCalendarDays(const boost::shared_ptr<QuantExt::InterpolatedIborIndex>& obj) {
				return qleCast<QuantExt::InterpolatedIborIndex>(obj, "InterpolatedIborIndex")->calendarDays();
		}

		bool qleInterpolatedIborIndexParCouponMode(const boost::shared_ptr<QuantExt::InterpolatedIborIndex>& obj) {
				return qleCast<QuantExt::InterpolatedIborIndex>(obj, "InterpolatedIborIndex")->parCouponMode();
		}

		long qleCrossAssetModelBrownians(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->brownians();
		}

		long qleCrossAssetModelAuxBrownians(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->auxBrownians();
		}

		long qleCrossAssetModelTotalNumberOfParameters(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->totalNumberOfParameters();
		}

		bool qleCrossAssetModelPiecewiseIntegrationWrapper(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->piecewiseIntegrationWrapper();
		}

		QuantLib::Real qleCrossAssetModelInfdkYY(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size argI, QuantLib::Time argT, QuantLib::Time argS, QuantLib::Time argT5, QuantLib::Real argZ, QuantLib::Real argY, QuantLib::Real irz) {
				return qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->infdkYY(argI, argT, argS, argT5, argZ, argY, irz);
		}

		QuantLib::Real qleFxBsParametrizationSigma(const boost::shared_ptr<QuantExt::Parametrization>& obj, QuantLib::Time argT) {
				return qleCast<QuantExt::FxBsParametrization>(obj, "FxBsParametrization")->sigma(argT);
		}

		QuantLib::Real qleFxBsParametrizationStdDeviation(const boost::shared_ptr<QuantExt::Parametrization>& obj, QuantLib::Time argT) {
				return qleCast<QuantExt::FxBsParametrization>(obj, "FxBsParametrization")->stdDeviation(argT);
		}

		std::vector<bool> qleHwModelMoveVolatilityRaw(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size argI) {
				return qleCast<QuantExt::HwModel>(obj, "HwModel")->MoveVolatilityRaw(argI);
		}

		long qleIrModelN(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return static_cast<long>(qleCast<QuantExt::IrModel>(obj, "IrModel")->n());
		}

		long qleIrModelM(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return static_cast<long>(qleCast<QuantExt::IrModel>(obj, "IrModel")->m());
		}

		long qleIrModelNAux(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return static_cast<long>(qleCast<QuantExt::IrModel>(obj, "IrModel")->n_aux());
		}

		long qleIrModelMAux(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return static_cast<long>(qleCast<QuantExt::IrModel>(obj, "IrModel")->m_aux());
		}

		QuantLib::Real qleIrModelNumeraire(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Time t, const QuantLib::Array& x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc) {
				return qleCast<QuantExt::IrModel>(obj, "IrModel")->numeraireRatio(t, x, dc);
		}

		QuantLib::Real qleIrModelDiscountBond(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Time t, QuantLib::Time T, const QuantLib::Array& x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc) {
				return qleCast<QuantExt::IrModel>(obj, "IrModel")->discountBond(t, T, x, dc);
		}

		QuantLib::Real qleIrModelShortRate(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Time t, const QuantLib::Array& x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc) {
				return qleCast<QuantExt::IrModel>(obj, "IrModel")->shortRate(t, x, dc);
		}

		QuantLib::Real qleLinearGaussMarkovModelBankAccountNumeraire(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Time t, QuantLib::Real x, QuantLib::Real y, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc) {
				return qleCast<QuantExt::LinearGaussMarkovModel>(obj, "LinearGaussMarkovModel")->bankAccountNumeraire(t, x, y, dc);
		}

		QuantLib::Real qleLinearGaussMarkovModelReducedDiscountBond(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Time t, QuantLib::Time T, QuantLib::Real x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc) {
				return qleCast<QuantExt::LinearGaussMarkovModel>(obj, "LinearGaussMarkovModel")->reducedDiscountBond(t, T, x, QuantLib::Null<QuantLib::Real>(), dc);
		}

		QuantLib::Real qleLinearGaussMarkovModelDiscountBondOption(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Option::Type type, QuantLib::Real K, QuantLib::Time t, QuantLib::Time S, QuantLib::Time T, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc) {
				return qleCast<QuantExt::LinearGaussMarkovModel>(obj, "LinearGaussMarkovModel")->discountBondOption(type, K, t, S, T, dc);
		}

		QuantLib::Real qleCrossAssetModelNumeraire(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size ccy, QuantLib::Time t, const QuantLib::Array& x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc) {
				return qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->numeraireRatio(ccy, t, x, dc);
		}

		QuantLib::Real qleCrossAssetModelBankAccountNumeraire(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size ccy, QuantLib::Time t, QuantLib::Real x, QuantLib::Real y, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc) {
				return qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->bankAccountNumeraire(ccy, t, x, y, dc);
		}

		QuantLib::Real qleCrossAssetModelDiscountBond(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size ccy, QuantLib::Time t, QuantLib::Time T, QuantLib::Real x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc) {
				return qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->discountBond(ccy, t, T, x, dc);
		}

		QuantLib::Real qleCrossAssetModelReducedDiscountBond(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size ccy, QuantLib::Time t, QuantLib::Time T, QuantLib::Real x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc) {
				return qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->reducedDiscountBond(ccy, t, T, x, QuantLib::Null<QuantLib::Real>(), dc);
		}

		QuantLib::Real qleCrossAssetModelDiscountBondOption(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size ccy, QuantLib::Option::Type type, QuantLib::Real K, QuantLib::Time t, QuantLib::Time S, QuantLib::Time T, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc) {
				return qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->discountBondOption(ccy, type, K, t, S, T, dc);
		}

		QuantLib::Real qleEquityIndex2PastFixing(const boost::shared_ptr<QuantExt::EquityIndex2>& obj, const QuantLib::Date& d) {
				return obj->pastFixing(d);
		}

		QuantLib::Real qleEquityIndex2ForecastFixingTime(const boost::shared_ptr<QuantExt::EquityIndex2>& obj, QuantLib::Time t, bool incDividend) {
				return obj->forecastFixing(t, incDividend);
		}

		QuantLib::Real qleEquityIndex2ForecastFixingDiv(const boost::shared_ptr<QuantExt::EquityIndex2>& obj, const QuantLib::Date& d, bool incDividend) {
				return obj->forecastFixing(d, incDividend);
		}

		QuantLib::Real qleFxIndexPastFixing(const boost::shared_ptr<QuantExt::FxIndex>& obj, const QuantLib::Date& d) {
				return obj->pastFixing(d);
		}

		QuantLib::Real qleFxIndexForecastFixingDate(const boost::shared_ptr<QuantExt::FxIndex>& obj, const QuantLib::Date& d) {
				return obj->forecastFixing(d);
		}

		QuantLib::Real qleCompositeIndexDividendsBetweenDates(const boost::shared_ptr<QuantLib::Index>& obj, const QuantLib::Date& s, const QuantLib::Date& e) {
				return qleCast<QuantExt::CompositeIndex>(obj, "CompositeIndex")->dividendsBetweenDates(s, e == QuantLib::Date() ? QuantLib::Date::maxDate() : e);
		}

		namespace {
				long qleAssetType(long t) {
						QL_REQUIRE(t >= 0 && t <= 5, "asset type must be between 0 and 5");
						return t;
				}
		}

		long qleCrossAssetModelBrowniansAsset(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->brownians(static_cast<QuantExt::CrossAssetModel::AssetType>(qleAssetType(t)), i));
		}

		long qleCrossAssetModelAuxBrowniansAsset(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->auxBrownians(static_cast<QuantExt::CrossAssetModel::AssetType>(qleAssetType(t)), i));
		}

		long qleCrossAssetModelStateVariablesAsset(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->stateVariables(static_cast<QuantExt::CrossAssetModel::AssetType>(qleAssetType(t)), i));
		}

		long qleCrossAssetModelComponents(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->components(static_cast<QuantExt::CrossAssetModel::AssetType>(qleAssetType(t))));
		}

		bool qleIrModelSupportsCache(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				qleCast<QuantExt::IrModel>(obj, "IrModel");
				return false;
		}

		QuantLib::Date qleModelImpliedYieldTermStructureReferenceDate(const boost::shared_ptr<QuantLib::YieldTermStructure>& obj) {
				return qleCast<QuantExt::ModelImpliedYieldTermStructure>(obj, "ModelImpliedYieldTermStructure")->referenceDate();
		}

		std::vector<bool> qleLinearGaussMarkovModelMoveVolatility(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size argI) {
				return qleCast<QuantExt::LinearGaussMarkovModel>(obj, "LinearGaussMarkovModel")->MoveVolatility(argI);
		}

		std::vector<bool> qleLinearGaussMarkovModelMoveReversion(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size argI) {
				return qleCast<QuantExt::LinearGaussMarkovModel>(obj, "LinearGaussMarkovModel")->MoveReversion(argI);
		}

		QuantLib::Currency qleCrossCcySwapEngineCurrency1(const boost::shared_ptr<QuantLib::PricingEngine>& obj) {
				return qleCast<QuantExt::CrossCcySwapEngine>(obj, "CrossCcySwapEngine")->currency1();
		}

		QuantLib::Currency qleCrossCcySwapEngineCurrency2(const boost::shared_ptr<QuantLib::PricingEngine>& obj) {
				return qleCast<QuantExt::CrossCcySwapEngine>(obj, "CrossCcySwapEngine")->currency2();
		}

		std::vector<std::string> qleDiscountingCurrencySwapEngineCurrencies(const boost::shared_ptr<QuantLib::PricingEngine>& obj) {
				return qleCodes(qleCast<QuantExt::DiscountingCurrencySwapEngine>(obj, "DiscountingCurrencySwapEngine")->currencies());
		}

		QuantLib::Currency qleDiscountingCurrencySwapEngineNpvCurrency(const boost::shared_ptr<QuantLib::PricingEngine>& obj) {
				return qleCast<QuantExt::DiscountingCurrencySwapEngine>(obj, "DiscountingCurrencySwapEngine")->npvCurrency();
		}

		std::vector<std::string> qleDiscountingCurrencySwapEngineDeltaGammaCurrencies(const boost::shared_ptr<QuantLib::PricingEngine>& obj) {
				return qleCodes(qleCast<QuantExt::DiscountingCurrencySwapEngineDeltaGamma>(obj, "DiscountingCurrencySwapEngineDeltaGamma")->currencies());
		}

		QuantLib::Currency qleDiscountingCurrencySwapEngineDeltaGammaNpvCurrency(const boost::shared_ptr<QuantLib::PricingEngine>& obj) {
				return qleCast<QuantExt::DiscountingCurrencySwapEngineDeltaGamma>(obj, "DiscountingCurrencySwapEngineDeltaGamma")->npvCurrency();
		}

		QuantLib::Currency qleDiscountingFxForwardEngineCurrency1(const boost::shared_ptr<QuantLib::PricingEngine>& obj) {
				return qleCast<QuantExt::DiscountingFxForwardEngine>(obj, "DiscountingFxForwardEngine")->currency1();
		}

		QuantLib::Currency qleDiscountingFxForwardEngineCurrency2(const boost::shared_ptr<QuantLib::PricingEngine>& obj) {
				return qleCast<QuantExt::DiscountingFxForwardEngine>(obj, "DiscountingFxForwardEngine")->currency2();
		}

		QuantLib::Currency qleDiscountingFxForwardEngineDeltaGammaDomCcy(const boost::shared_ptr<QuantLib::PricingEngine>& obj) {
				return qleCast<QuantExt::DiscountingFxForwardEngineDeltaGamma>(obj, "DiscountingFxForwardEngineDeltaGamma")->domCcy();
		}

		QuantLib::Currency qleDiscountingFxForwardEngineDeltaGammaForCcy(const boost::shared_ptr<QuantLib::PricingEngine>& obj) {
				return qleCast<QuantExt::DiscountingFxForwardEngineDeltaGamma>(obj, "DiscountingFxForwardEngineDeltaGamma")->forCcy();
		}

		QuantLib::Real qleExceptionQuoteQuote(const boost::shared_ptr<QuantLib::Quote>& obj) {
				return qleCast<QuantExt::ExceptionQuote>(obj, "ExceptionQuote")->quote();
		}

		QuantLib::Real qleLogQuoteQuote(const boost::shared_ptr<QuantLib::Quote>& obj) {
				return qleCast<QuantExt::LogQuote>(obj, "LogQuote")->quote();
		}

		QuantLib::Real qleAverageOISRateHelperOnSpread(const boost::shared_ptr<QuantLib::RateHelper>& obj) {
				return qleCast<QuantExt::AverageOISRateHelper>(obj, "AverageOISRateHelper")->onSpread();
		}

		QuantLib::Real qleBondYieldShiftedCurveTermStructureBondSpread(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::BondYieldShiftedCurveTermStructure>(obj, "BondYieldShiftedCurveTermStructure")->bondSpread();
		}

		QuantLib::Real qleBondYieldShiftedCurveTermStructureDuration(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::BondYieldShiftedCurveTermStructure>(obj, "BondYieldShiftedCurveTermStructure")->duration();
		}

		QuantLib::Date qleIborFallbackCurveSwitchDate(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::IborFallbackCurve>(obj, "IborFallbackCurve")->switchDate();
		}

		QuantLib::DayCounter qleImpliedDefaultTermStructureDayCounter(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ImpliedDefaultTermStructure>(obj, "ImpliedDefaultTermStructure")->dayCounter();
		}

		QuantLib::Calendar qleImpliedDefaultTermStructureCalendar(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ImpliedDefaultTermStructure>(obj, "ImpliedDefaultTermStructure")->calendar();
		}

		long qleImpliedDefaultTermStructureSettlementDays(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ImpliedDefaultTermStructure>(obj, "ImpliedDefaultTermStructure")->settlementDays();
		}

		QuantLib::Date qleImpliedDefaultTermStructureMaxDate(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ImpliedDefaultTermStructure>(obj, "ImpliedDefaultTermStructure")->maxDate();
		}

		std::vector<QuantLib::Date> qleImpliedDefaultTermStructureJumpDates(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ImpliedDefaultTermStructure>(obj, "ImpliedDefaultTermStructure")->jumpDates();
		}

		std::vector<QuantLib::Real> qleImpliedDefaultTermStructureJumpTimes(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ImpliedDefaultTermStructure>(obj, "ImpliedDefaultTermStructure")->jumpTimes();
		}

		QuantLib::DayCounter qleImpliedTermStructureDayCounter(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ImpliedTermStructure>(obj, "ImpliedTermStructure")->dayCounter();
		}

		QuantLib::Calendar qleImpliedTermStructureCalendar(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ImpliedTermStructure>(obj, "ImpliedTermStructure")->calendar();
		}

		long qleImpliedTermStructureSettlementDays(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ImpliedTermStructure>(obj, "ImpliedTermStructure")->settlementDays();
		}

		QuantLib::Date qleImpliedTermStructureMaxDate(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ImpliedTermStructure>(obj, "ImpliedTermStructure")->maxDate();
		}

		long qlePriceTermStructureAdapterSpotDays(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::PriceTermStructureAdapter>(obj, "PriceTermStructureAdapter")->spotDays();
		}

		QuantLib::Calendar qlePriceTermStructureAdapterSpotCalendar(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::PriceTermStructureAdapter>(obj, "PriceTermStructureAdapter")->spotCalendar();
		}

		QuantLib::Period qleProxyOptionletVolatilityBaseRateComputationPeriod(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ProxyOptionletVolatility>(obj, "ProxyOptionletVolatility")->baseRateComputationPeriod();
		}

		QuantLib::Period qleProxyOptionletVolatilityTargetRateComputationPeriod(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ProxyOptionletVolatility>(obj, "ProxyOptionletVolatility")->targetRateComputationPeriod();
		}

		QuantLib::Real qleProxyOptionletVolatilityScalingFactor(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::ProxyOptionletVolatility>(obj, "ProxyOptionletVolatility")->scalingFactor();
		}

		QuantLib::Real qleSpreadedIndexYieldCurveSpread(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::SpreadedIndexYieldCurve>(obj, "SpreadedIndexYieldCurve")->spread();
		}

		QuantLib::Real qleSpreadedPriceTermStructurePriceWithoutSpread(const boost::shared_ptr<QuantExt::PriceTermStructure>& obj, QuantLib::Time argT) {
				return qleCast<QuantExt::SpreadedPriceTermStructure>(obj, "SpreadedPriceTermStructure")->priceWithoutSpread(argT);
		}

		std::vector<QuantLib::Real> qleStrippedYoYInflationOptionletVolYoyoptionletStrikes(const boost::shared_ptr<QuantLib::TermStructure>& obj, QuantLib::Size argI) {
				return qleCast<QuantExt::StrippedYoYInflationOptionletVol>(obj, "StrippedYoYInflationOptionletVol")->yoyoptionletStrikes(argI);
		}

		std::vector<QuantLib::Real> qleStrippedYoYInflationOptionletVolYoyoptionletVolatilities(const boost::shared_ptr<QuantLib::TermStructure>& obj, QuantLib::Size argI) {
				return qleCast<QuantExt::StrippedYoYInflationOptionletVol>(obj, "StrippedYoYInflationOptionletVol")->yoyoptionletVolatilities(argI);
		}

		std::vector<QuantLib::Date> qleStrippedYoYInflationOptionletVolYoyoptionletFixingDates(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::StrippedYoYInflationOptionletVol>(obj, "StrippedYoYInflationOptionletVol")->yoyoptionletFixingDates();
		}

		std::vector<QuantLib::Real> qleStrippedYoYInflationOptionletVolYoyoptionletFixingTimes(const boost::shared_ptr<QuantLib::TermStructure>& obj) {
				return qleCast<QuantExt::StrippedYoYInflationOptionletVol>(obj, "StrippedYoYInflationOptionletVol")->yoyoptionletFixingTimes();
		}

		QuantLib::Calendar qleFxSettlementConventionSettlementCalendar(const boost::shared_ptr<QuantExt::FxSettlementConvention>& obj) {
				return qleCast<QuantExt::FxSettlementConvention>(obj, "FxSettlementConvention")->settlementCalendar();
		}

		namespace {
				std::string qleMeasure(QuantExt::IrModel::Measure m) {
						return m == QuantExt::IrModel::Measure::LGM ? "LGM" : "BA";
				}
				template <class D>
				std::vector<std::vector<ObjectHandler::property_t> > qleCalibrationInfo(bool valid, QuantLib::Real rmse, const std::vector<D>& data) {
						std::vector<std::vector<ObjectHandler::property_t> > r;
						std::vector<ObjectHandler::property_t> h;
						h.push_back(std::string("valid")); h.push_back(valid); h.push_back(std::string("rmse"));
						h.push_back(rmse == QuantLib::Null<QuantLib::Real>() ? ObjectHandler::property_t(std::string()) : ObjectHandler::property_t(rmse));
						h.push_back(std::string());
						r.push_back(h);
						const char* names[] = {"modelTime", "modelVol", "marketVol", "modelValue", "marketValue"};
						std::vector<ObjectHandler::property_t> hdr;
						for (const char* n : names) hdr.push_back(std::string(n));
						r.push_back(hdr);
						for (const D& d : data) {
								std::vector<ObjectHandler::property_t> row;
								row.push_back(d.modelTime); row.push_back(d.modelVol); row.push_back(d.marketVol);
								row.push_back(d.modelValue); row.push_back(d.marketValue);
								r.push_back(row);
						}
						return r;
				}
		}

		long qleCrossAssetModelCcyIndex(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, const QuantLib::Currency& arg) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->ccyIndex(arg));
		}

		long qleCrossAssetModelEqIndex(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, const std::string& arg) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->eqIndex(arg));
		}

		long qleCrossAssetModelInfIndex(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, const std::string& arg) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->infIndex(arg));
		}

		long qleCrossAssetModelCrName(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, const std::string& arg) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->crName(arg));
		}

		long qleCrossAssetModelComIndex(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, const std::string& arg) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->comIndex(arg));
		}

		long qleCrossAssetModelIdx(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->idx(static_cast<QuantExt::CrossAssetModel::AssetType>(qleAssetType(t)), i));
		}

		long qleCrossAssetModelCIdx(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i, QuantLib::Size offset) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->cIdx(static_cast<QuantExt::CrossAssetModel::AssetType>(qleAssetType(t)), i, offset));
		}

		long qleCrossAssetModelWIdx(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i, QuantLib::Size offset) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->wIdx(static_cast<QuantExt::CrossAssetModel::AssetType>(qleAssetType(t)), i, offset));
		}

		long qleCrossAssetModelPIdx(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i, QuantLib::Size offset) {
				return static_cast<long>(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->pIdx(static_cast<QuantExt::CrossAssetModel::AssetType>(qleAssetType(t)), i, offset));
		}

		std::string qleCrossAssetModelMeasure(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return qleMeasure(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->measure());
		}

		std::string qleCrossAssetModelDiscretization(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return qleToString(qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->discretization());
		}

		std::vector<std::string> qleCrossAssetModelParametrizations(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				std::vector<std::string> r;
				for (const auto& p : qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->parametrizations()) r.push_back(p->name().empty() ? p->currency().code() : p->name());
				return r;
		}

		std::vector<QuantLib::Real> qleCrossAssetModelInfdkI(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size i, QuantLib::Real t, QuantLib::Real T, QuantLib::Real z, QuantLib::Real y) {
				std::pair<QuantLib::Real, QuantLib::Real> p = qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->infdkI(i, t, T, z, y);
				return std::vector<QuantLib::Real>{p.first, p.second};
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCrS(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size i, QuantLib::Size ccy, QuantLib::Real t, QuantLib::Real T, QuantLib::Real z, QuantLib::Real y) {
				std::pair<QuantLib::Real, QuantLib::Real> p = qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->crS(i, ccy, t, T, z, y);
				return std::vector<QuantLib::Real>{p.first, p.second};
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCrlgm1fS(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size i, QuantLib::Size ccy, QuantLib::Real t, QuantLib::Real T, QuantLib::Real z, QuantLib::Real y) {
				std::pair<QuantLib::Real, QuantLib::Real> p = qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->crlgm1fS(i, ccy, t, T, z, y);
				return std::vector<QuantLib::Real>{p.first, p.second};
		}

		std::vector<QuantLib::Real> qleCrossAssetModelCrcirppS(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size i, QuantLib::Real t, QuantLib::Real T, QuantLib::Real z, QuantLib::Real y) {
				std::pair<QuantLib::Real, QuantLib::Real> p = qleCast<QuantExt::CrossAssetModel>(obj, "CrossAssetModel")->crcirppS(i, t, T, z, y);
				return std::vector<QuantLib::Real>{p.first, p.second};
		}

		std::string qleHwModelDiscretization(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return qleCast<QuantExt::HwModel>(obj, "HwModel")->discretization() == QuantExt::HwModel::Discretization::Euler ? "Euler" : "Exact";
		}

		std::string qleIrModelMeasure(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				return qleMeasure(qleCast<QuantExt::IrModel>(obj, "IrModel")->measure());
		}

		std::vector<QuantLib::Real> qleIrModelInitialValue(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				QuantLib::Array a = qleCast<QuantExt::IrModel>(obj, "IrModel")->initialValues();
				return std::vector<QuantLib::Real>(a.begin(), a.end());
		}

		std::vector<std::vector<ObjectHandler::property_t> > qleLinearGaussMarkovModelCalibrationInfo(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				const auto& info = qleCast<QuantExt::LinearGaussMarkovModel>(obj, "LinearGaussMarkovModel")->getCalibrationInfo();
				return qleCalibrationInfo(info.valid, info.rmse, info.lgmCalibrationData);
		}

		std::vector<std::vector<ObjectHandler::property_t> > qleHwModelCalibrationInfo(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj) {
				const auto& info = qleCast<QuantExt::HwModel>(obj, "HwModel")->getCalibrationInfo();
				return qleCalibrationInfo(info.valid, info.rmse, info.hwCalibrationData);
		}

		std::string qleBondIndexPriceQuoteMethod(const boost::shared_ptr<QuantLib::Index>& obj) {
				return qleCast<QuantExt::BondIndex>(obj, "BondIndex")->priceQuoteMethod() == QuantExt::BondIndex::PriceQuoteMethod::PercentageOfPar ? "PercentageOfPar" : "CurrencyPerUnit";
		}

		std::vector<std::string> qleCompositeIndexIndices(const boost::shared_ptr<QuantLib::Index>& obj) {
				std::vector<std::string> r;
				for (const auto& i : qleCast<QuantExt::CompositeIndex>(obj, "CompositeIndex")->indices()) r.push_back(i->name());
				return r;
		}

		std::vector<std::string> qleCompositeIndexFxConversion(const boost::shared_ptr<QuantLib::Index>& obj) {
				std::vector<std::string> r;
				for (const auto& i : qleCast<QuantExt::CompositeIndex>(obj, "CompositeIndex")->fxConversion()) r.push_back(i ? i->name() : std::string());
				return r;
		}

		std::vector<std::vector<ObjectHandler::property_t> > qleEquityIndex2DividendFixings(const boost::shared_ptr<QuantExt::EquityIndex2>& obj) {
				std::vector<std::vector<ObjectHandler::property_t> > r;
				for (const QuantExt::Dividend& d : obj->dividendFixings()) {
						std::vector<ObjectHandler::property_t> row;
						row.push_back(static_cast<long>(d.exDate.serialNumber()));
						row.push_back(d.payDate == QuantLib::Date() ? ObjectHandler::property_t(std::string()) : ObjectHandler::property_t(static_cast<long>(d.payDate.serialNumber())));
						row.push_back(d.rate);
						row.push_back(d.announcementDate == QuantLib::Date() ? ObjectHandler::property_t(std::string()) : ObjectHandler::property_t(static_cast<long>(d.announcementDate.serialNumber())));
						r.push_back(row);
				}
				if (r.empty()) r.push_back(std::vector<ObjectHandler::property_t>(1, ObjectHandler::property_t(std::string("no dividends"))));
				return r;
		}


}
