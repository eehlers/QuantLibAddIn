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

#ifndef qla_qle_inspectors_hpp
#define qla_qle_inspectors_hpp

#include <ql/handle.hpp>
#include <ql/quote.hpp>
#include <ql/index.hpp>
#include <ql/pricingengine.hpp>
#include <ql/termstructure.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <ql/termstructures/bootstraphelper.hpp>
#include <ql/termstructures/yield/ratehelpers.hpp>
#include <ql/cashflows/couponpricer.hpp>
#include <ql/math/interpolation.hpp>
#include <ql/time/date.hpp>
#include <ql/time/period.hpp>
#include <ql/time/calendar.hpp>
#include <ql/time/daycounter.hpp>
#include <ql/currency.hpp>
#include <qle/models/parametrization.hpp>
#include <qle/models/linkablecalibratedmodel.hpp>
#include <qle/termstructures/pricetermstructure.hpp>
#include <qle/termstructures/correlationtermstructure.hpp>
#include <qle/indexes/equityindex.hpp>
#include <qle/indexes/fxindex.hpp>
#include <qle/indexes/interpolatediborindex.hpp>
#include <qle/indexes/fallbackiborindex.hpp>
#include <qle/indexes/bondindex.hpp>
#include <qle/indexes/bondfuturesindex.hpp>
#include <qle/time/fxdategeneration.hpp>
#include <oh/property.hpp>
#include <boost/shared_ptr.hpp>
#include <string>
#include <vector>

namespace QuantLibAddin {

		QuantLib::Real qleOvernightIndexedCouponPricerEffectiveSpread(const boost::shared_ptr<QuantLib::FloatingRateCouponPricer>& obj);
		QuantLib::Real qleOvernightIndexedCouponPricerEffectiveIndexFixing(const boost::shared_ptr<QuantLib::FloatingRateCouponPricer>& obj);
		QuantLib::Date qleBMAIndexWrapperAdjustedFixingDate(const boost::shared_ptr<QuantLib::Index>& obj, const QuantLib::Date& fixingDate);
		QuantLib::Real qleBondFuturesIndexForecastFixing(const boost::shared_ptr<QuantExt::BondFuturesIndex>& obj, const QuantLib::Date& fixingDate);
		std::string qleBondFuturesIndexFutureContract(const boost::shared_ptr<QuantExt::BondFuturesIndex>& obj);
		QuantLib::Date qleBondFuturesIndexFutureExpiryDate(const boost::shared_ptr<QuantExt::BondFuturesIndex>& obj);
		QuantLib::Real qleBondFuturesIndexConversionFactor(const boost::shared_ptr<QuantExt::BondFuturesIndex>& obj);
		bool qleBondFuturesIndexDirty(const boost::shared_ptr<QuantExt::BondFuturesIndex>& obj);
		QuantLib::Real qleBondIndexForecastFixing(const boost::shared_ptr<QuantLib::Index>& obj, const QuantLib::Date& fixingDate);
		std::string qleBondIndexSecurityName(const boost::shared_ptr<QuantLib::Index>& obj);
		bool qleBondIndexDirty(const boost::shared_ptr<QuantLib::Index>& obj);
		bool qleBondIndexRelative(const boost::shared_ptr<QuantLib::Index>& obj);
		bool qleBondIndexConditionalOnSurvival(const boost::shared_ptr<QuantLib::Index>& obj);
		QuantLib::Date qleBondIndexIssueDate(const boost::shared_ptr<QuantLib::Index>& obj);
		QuantLib::Real qleBondIndexPriceQuoteBaseValue(const boost::shared_ptr<QuantLib::Index>& obj);
		std::vector<QuantLib::Real> qleCompositeIndexWeights(const boost::shared_ptr<QuantLib::Index>& obj);
		QuantLib::BusinessDayConvention qleConstantMaturityBondIndexConvention(const boost::shared_ptr<QuantLib::Index>& obj);
		bool qleConstantMaturityBondIndexEndOfMonth(const boost::shared_ptr<QuantLib::Index>& obj);
		QuantLib::Currency qleEquityIndex2Currency(const boost::shared_ptr<QuantExt::EquityIndex2>& obj);
		std::string qleEquityIndex2FamilyName(const boost::shared_ptr<QuantExt::EquityIndex2>& obj);
		QuantLib::Real qleEquityIndex2ForecastFixing(const boost::shared_ptr<QuantExt::EquityIndex2>& obj, const QuantLib::Date& fixingDate);
		QuantLib::Real qleFallbackOvernightIndexSpread(const boost::shared_ptr<QuantLib::Index>& obj);
		QuantLib::Date qleFallbackOvernightIndexSwitchDate(const boost::shared_ptr<QuantLib::Index>& obj);
		std::string qleFxIndexFamilyName(const boost::shared_ptr<QuantExt::FxIndex>& obj);
		long qleFxIndexFixingDays(const boost::shared_ptr<QuantExt::FxIndex>& obj);
		QuantLib::Date qleFxIndexFixingDate(const boost::shared_ptr<QuantExt::FxIndex>& obj, const QuantLib::Date& valueDate);
		bool qleFxIndexUseQuote(const boost::shared_ptr<QuantExt::FxIndex>& obj);
		QuantLib::Date qleFxIndexValueDate(const boost::shared_ptr<QuantExt::FxIndex>& obj, const QuantLib::Date& fixingDate);
		QuantLib::Real qleFxIndexForecastFixing(const boost::shared_ptr<QuantExt::FxIndex>& obj, QuantLib::Time fixingTime);
		QuantLib::Date qleGenericIndexExpiry(const boost::shared_ptr<QuantLib::Index>& obj);
		long qleInterpolatedIborIndexCalendarDays(const boost::shared_ptr<QuantExt::InterpolatedIborIndex>& obj);
		bool qleInterpolatedIborIndexParCouponMode(const boost::shared_ptr<QuantExt::InterpolatedIborIndex>& obj);
		long qleCrossAssetModelBrownians(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		long qleCrossAssetModelAuxBrownians(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		long qleCrossAssetModelTotalNumberOfParameters(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		bool qleCrossAssetModelPiecewiseIntegrationWrapper(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		QuantLib::Real qleCrossAssetModelInfdkYY(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size argI, QuantLib::Time argT, QuantLib::Time argS, QuantLib::Time argT5, QuantLib::Real argZ, QuantLib::Real argY, QuantLib::Real irz);
		QuantLib::Real qleFxBsParametrizationSigma(const boost::shared_ptr<QuantExt::Parametrization>& obj, QuantLib::Time argT);
		QuantLib::Real qleFxBsParametrizationStdDeviation(const boost::shared_ptr<QuantExt::Parametrization>& obj, QuantLib::Time argT);
		std::vector<bool> qleHwModelMoveVolatilityRaw(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size argI);
		long qleIrModelN(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		long qleIrModelM(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		long qleIrModelNAux(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		long qleIrModelMAux(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		QuantLib::Real qleIrModelNumeraire(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Time t, const QuantLib::Array& x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc);
		QuantLib::Real qleIrModelDiscountBond(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Time t, QuantLib::Time T, const QuantLib::Array& x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc);
		QuantLib::Real qleIrModelShortRate(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Time t, const QuantLib::Array& x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc);
		QuantLib::Real qleLinearGaussMarkovModelBankAccountNumeraire(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Time t, QuantLib::Real x, QuantLib::Real y, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc);
		QuantLib::Real qleLinearGaussMarkovModelReducedDiscountBond(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Time t, QuantLib::Time T, QuantLib::Real x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc);
		QuantLib::Real qleLinearGaussMarkovModelDiscountBondOption(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Option::Type type, QuantLib::Real K, QuantLib::Time t, QuantLib::Time S, QuantLib::Time T, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc);
		QuantLib::Real qleCrossAssetModelNumeraire(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size ccy, QuantLib::Time t, const QuantLib::Array& x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc);
		QuantLib::Real qleCrossAssetModelBankAccountNumeraire(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size ccy, QuantLib::Time t, QuantLib::Real x, QuantLib::Real y, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc);
		QuantLib::Real qleCrossAssetModelDiscountBond(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size ccy, QuantLib::Time t, QuantLib::Time T, QuantLib::Real x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc);
		QuantLib::Real qleCrossAssetModelReducedDiscountBond(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size ccy, QuantLib::Time t, QuantLib::Time T, QuantLib::Real x, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc);
		QuantLib::Real qleCrossAssetModelDiscountBondOption(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size ccy, QuantLib::Option::Type type, QuantLib::Real K, QuantLib::Time t, QuantLib::Time S, QuantLib::Time T, const QuantLib::Handle<QuantLib::YieldTermStructure>& dc);
		QuantLib::Real qleEquityIndex2PastFixing(const boost::shared_ptr<QuantExt::EquityIndex2>& obj, const QuantLib::Date& d);
		QuantLib::Real qleEquityIndex2ForecastFixingTime(const boost::shared_ptr<QuantExt::EquityIndex2>& obj, QuantLib::Time t, bool incDividend);
		QuantLib::Real qleEquityIndex2ForecastFixingDiv(const boost::shared_ptr<QuantExt::EquityIndex2>& obj, const QuantLib::Date& d, bool incDividend);
		QuantLib::Real qleFxIndexPastFixing(const boost::shared_ptr<QuantExt::FxIndex>& obj, const QuantLib::Date& d);
		QuantLib::Real qleFxIndexForecastFixingDate(const boost::shared_ptr<QuantExt::FxIndex>& obj, const QuantLib::Date& d);
		QuantLib::Real qleCompositeIndexDividendsBetweenDates(const boost::shared_ptr<QuantLib::Index>& obj, const QuantLib::Date& s, const QuantLib::Date& e);
		long qleCrossAssetModelBrowniansAsset(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i);
		long qleCrossAssetModelAuxBrowniansAsset(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i);
		long qleCrossAssetModelStateVariablesAsset(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i);
		long qleCrossAssetModelComponents(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t);
		bool qleIrModelSupportsCache(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		QuantLib::Date qleModelImpliedYieldTermStructureReferenceDate(const boost::shared_ptr<QuantLib::YieldTermStructure>& obj);
		std::vector<bool> qleLinearGaussMarkovModelMoveVolatility(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size argI);
		std::vector<bool> qleLinearGaussMarkovModelMoveReversion(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size argI);
		QuantLib::Currency qleCrossCcySwapEngineCurrency1(const boost::shared_ptr<QuantLib::PricingEngine>& obj);
		QuantLib::Currency qleCrossCcySwapEngineCurrency2(const boost::shared_ptr<QuantLib::PricingEngine>& obj);
		std::vector<std::string> qleDiscountingCurrencySwapEngineCurrencies(const boost::shared_ptr<QuantLib::PricingEngine>& obj);
		QuantLib::Currency qleDiscountingCurrencySwapEngineNpvCurrency(const boost::shared_ptr<QuantLib::PricingEngine>& obj);
		std::vector<std::string> qleDiscountingCurrencySwapEngineDeltaGammaCurrencies(const boost::shared_ptr<QuantLib::PricingEngine>& obj);
		QuantLib::Currency qleDiscountingCurrencySwapEngineDeltaGammaNpvCurrency(const boost::shared_ptr<QuantLib::PricingEngine>& obj);
		QuantLib::Currency qleDiscountingFxForwardEngineCurrency1(const boost::shared_ptr<QuantLib::PricingEngine>& obj);
		QuantLib::Currency qleDiscountingFxForwardEngineCurrency2(const boost::shared_ptr<QuantLib::PricingEngine>& obj);
		QuantLib::Currency qleDiscountingFxForwardEngineDeltaGammaDomCcy(const boost::shared_ptr<QuantLib::PricingEngine>& obj);
		QuantLib::Currency qleDiscountingFxForwardEngineDeltaGammaForCcy(const boost::shared_ptr<QuantLib::PricingEngine>& obj);
		QuantLib::Real qleExceptionQuoteQuote(const boost::shared_ptr<QuantLib::Quote>& obj);
		QuantLib::Real qleLogQuoteQuote(const boost::shared_ptr<QuantLib::Quote>& obj);
		QuantLib::Real qleAverageOISRateHelperOnSpread(const boost::shared_ptr<QuantLib::RateHelper>& obj);
		QuantLib::Real qleBondYieldShiftedCurveTermStructureBondSpread(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Real qleBondYieldShiftedCurveTermStructureDuration(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Date qleIborFallbackCurveSwitchDate(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::DayCounter qleImpliedDefaultTermStructureDayCounter(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Calendar qleImpliedDefaultTermStructureCalendar(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		long qleImpliedDefaultTermStructureSettlementDays(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Date qleImpliedDefaultTermStructureMaxDate(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		std::vector<QuantLib::Date> qleImpliedDefaultTermStructureJumpDates(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		std::vector<QuantLib::Real> qleImpliedDefaultTermStructureJumpTimes(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::DayCounter qleImpliedTermStructureDayCounter(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Calendar qleImpliedTermStructureCalendar(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		long qleImpliedTermStructureSettlementDays(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Date qleImpliedTermStructureMaxDate(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		long qlePriceTermStructureAdapterSpotDays(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Calendar qlePriceTermStructureAdapterSpotCalendar(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Period qleProxyOptionletVolatilityBaseRateComputationPeriod(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Period qleProxyOptionletVolatilityTargetRateComputationPeriod(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Real qleProxyOptionletVolatilityScalingFactor(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Real qleSpreadedIndexYieldCurveSpread(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Real qleSpreadedPriceTermStructurePriceWithoutSpread(const boost::shared_ptr<QuantExt::PriceTermStructure>& obj, QuantLib::Time argT);
		std::vector<QuantLib::Real> qleStrippedYoYInflationOptionletVolYoyoptionletStrikes(const boost::shared_ptr<QuantLib::TermStructure>& obj, QuantLib::Size argI);
		std::vector<QuantLib::Real> qleStrippedYoYInflationOptionletVolYoyoptionletVolatilities(const boost::shared_ptr<QuantLib::TermStructure>& obj, QuantLib::Size argI);
		std::vector<QuantLib::Date> qleStrippedYoYInflationOptionletVolYoyoptionletFixingDates(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		std::vector<QuantLib::Real> qleStrippedYoYInflationOptionletVolYoyoptionletFixingTimes(const boost::shared_ptr<QuantLib::TermStructure>& obj);
		QuantLib::Calendar qleFxSettlementConventionSettlementCalendar(const boost::shared_ptr<QuantExt::FxSettlementConvention>& obj);

		long qleCrossAssetModelCcyIndex(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, const QuantLib::Currency& arg);
		long qleCrossAssetModelEqIndex(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, const std::string& arg);
		long qleCrossAssetModelInfIndex(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, const std::string& arg);
		long qleCrossAssetModelCrName(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, const std::string& arg);
		long qleCrossAssetModelComIndex(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, const std::string& arg);
		long qleCrossAssetModelIdx(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i);
		long qleCrossAssetModelCIdx(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i, QuantLib::Size offset);
		long qleCrossAssetModelWIdx(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i, QuantLib::Size offset);
		long qleCrossAssetModelPIdx(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, long t, QuantLib::Size i, QuantLib::Size offset);
		std::string qleCrossAssetModelMeasure(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		std::string qleCrossAssetModelDiscretization(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		std::vector<std::string> qleCrossAssetModelParametrizations(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		std::vector<QuantLib::Real> qleCrossAssetModelInfdkI(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size i, QuantLib::Real t, QuantLib::Real T, QuantLib::Real z, QuantLib::Real y);
		std::vector<QuantLib::Real> qleCrossAssetModelCrS(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size i, QuantLib::Size ccy, QuantLib::Real t, QuantLib::Real T, QuantLib::Real z, QuantLib::Real y);
		std::vector<QuantLib::Real> qleCrossAssetModelCrlgm1fS(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size i, QuantLib::Size ccy, QuantLib::Real t, QuantLib::Real T, QuantLib::Real z, QuantLib::Real y);
		std::vector<QuantLib::Real> qleCrossAssetModelCrcirppS(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj, QuantLib::Size i, QuantLib::Real t, QuantLib::Real T, QuantLib::Real z, QuantLib::Real y);
		std::string qleHwModelDiscretization(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		std::string qleIrModelMeasure(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		std::vector<QuantLib::Real> qleIrModelInitialValue(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		std::vector<std::vector<ObjectHandler::property_t> > qleLinearGaussMarkovModelCalibrationInfo(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		std::vector<std::vector<ObjectHandler::property_t> > qleHwModelCalibrationInfo(const boost::shared_ptr<QuantExt::LinkableCalibratedModel>& obj);
		std::string qleBondIndexPriceQuoteMethod(const boost::shared_ptr<QuantLib::Index>& obj);
		std::vector<std::string> qleCompositeIndexIndices(const boost::shared_ptr<QuantLib::Index>& obj);
		std::vector<std::string> qleCompositeIndexFxConversion(const boost::shared_ptr<QuantLib::Index>& obj);
		std::vector<std::vector<ObjectHandler::property_t> > qleEquityIndex2DividendFixings(const boost::shared_ptr<QuantExt::EquityIndex2>& obj);

}

#endif
