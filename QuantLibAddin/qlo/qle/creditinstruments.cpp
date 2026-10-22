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

#include <qlo/qle/creditinstruments.hpp>

#include <ql/time/schedule.hpp>
#include <ql/exercise.hpp>
#include <ql/instruments/creditdefaultswap.hpp>
#include <qle/instruments/cdsoption.hpp>
#include <qle/instruments/indexcreditdefaultswap.hpp>
#include <qle/instruments/indexcdsoption.hpp>
#include <qle/instruments/makecds.hpp>
#include <qle/instruments/creditlinkedswap.hpp>
#include <qle/instruments/syntheticcdo.hpp>
#include <qle/models/basket.hpp>
#include <qle/models/gaussianlhplossmodel.hpp>
#include <qle/models/extendedconstantlosslatentmodel.hpp>
#include <qle/models/poollossmodel.hpp>
#include <qle/pricingengines/indexcdstrancheengine.hpp>
#include <qle/pricingengines/midpointcdoengine.hpp>
#include <qle/termstructures/credit/basecorrelationstructure.hpp>
#include <qle/quotes/basecorrelationquote.hpp>
#include <ql/experimental/credit/pool.hpp>
#include <ql/experimental/credit/issuer.hpp>
#include <ql/experimental/credit/defaultprobabilitykey.hpp>
#include <ql/currencies/europe.hpp>

using boost::shared_ptr;

namespace QuantLibAddin {

		namespace {
				typedef shared_ptr<QuantLib::Instrument> InstPtr;
				template <class T> shared_ptr<T> castTo(const InstPtr& p, const char* what) {
						shared_ptr<T> r = boost::dynamic_pointer_cast<T>(p);
						QL_REQUIRE(r, "instrument is not a " << what);
						return r;
				}
				QuantExt::CdsOption::StrikeType strikeTypeFor(const std::string& s) {
						if (s == "Spread")
								return QuantExt::CdsOption::Spread;
						if (s == "Price")
								return QuantExt::CdsOption::Price;
						QL_FAIL("unknown strike type '" << s << "', expected Spread or Price");
				}
				QuantLib::CreditDefaultSwap::ProtectionPaymentTime paymentTimeFor(const std::string& s) {
						if (s == "atDefault")
								return QuantLib::CreditDefaultSwap::ProtectionPaymentTime::atDefault;
						if (s == "atPeriodEnd")
								return QuantLib::CreditDefaultSwap::ProtectionPaymentTime::atPeriodEnd;
						if (s == "atMaturity")
								return QuantLib::CreditDefaultSwap::ProtectionPaymentTime::atMaturity;
						QL_FAIL("unknown protection payment time '" << s << "', expected atDefault, atPeriodEnd or atMaturity");
				}
				QuantExt::CreditLinkedSwap::LegType legTypeFor(const std::string& s) {
						if (s == "IndependentPayments")
								return QuantExt::CreditLinkedSwap::LegType::IndependentPayments;
						if (s == "ContingentPayments")
								return QuantExt::CreditLinkedSwap::LegType::ContingentPayments;
						if (s == "DefaultPayments")
								return QuantExt::CreditLinkedSwap::LegType::DefaultPayments;
						if (s == "RecoveryPayments")
								return QuantExt::CreditLinkedSwap::LegType::RecoveryPayments;
						QL_FAIL("unknown leg type '" << s << "'");
				}
		}

		QleCdsOption::QleCdsOption(const QleCProps& properties, const shared_ptr<QuantLib::CreditDefaultSwap>& swap,
															 const shared_ptr<QuantLib::Exercise>& exercise, bool knocksOut, QuantLib::Real strike,
															 const std::string& strikeType, QuantLib::Settlement::Type settlementType,
															 bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(
						new QuantExt::CdsOption(swap, exercise, knocksOut, strike, strikeTypeFor(strikeType), settlementType));
		}

		QleIndexCreditDefaultSwap::QleIndexCreditDefaultSwap(
				const QleCProps& properties, QuantLib::Protection::Side side, QuantLib::Real notional,
				const std::vector<QuantLib::Real>& underlyingNotionals, QuantLib::Rate upfront, QuantLib::Rate spread,
				const shared_ptr<QuantLib::Schedule>& schedule, QuantLib::BusinessDayConvention paymentConvention,
				const QuantLib::DayCounter& dayCounter, bool settlesAccrual, bool paysAtDefaultTime,
				const QuantLib::Date& protectionStart, const QuantLib::Date& upfrontDate, bool permanent)
		: Instrument(properties, permanent) {
				QuantLib::CreditDefaultSwap::ProtectionPaymentTime ppt =
						paysAtDefaultTime ? QuantLib::CreditDefaultSwap::ProtectionPaymentTime::atDefault
															: QuantLib::CreditDefaultSwap::ProtectionPaymentTime::atPeriodEnd;
				libraryObject_ = InstPtr(new QuantExt::IndexCreditDefaultSwap(
						side, notional, underlyingNotionals, upfront, spread, *schedule, paymentConvention, dayCounter,
						settlesAccrual, ppt, protectionStart, upfrontDate));
		}

		QleIndexCdsOption::QleIndexCdsOption(const QleCProps& properties, const shared_ptr<QuantLib::Instrument>& swap,
																				 const shared_ptr<QuantLib::Exercise>& exercise, QuantLib::Real strike,
																				 const std::string& strikeType, QuantLib::Settlement::Type settlementType,
																				 QuantLib::Real tradeDateNotional, QuantLib::Real realisedFep,
																				 const QuantLib::Period& indexTerm, bool permanent)
		: Instrument(properties, permanent) {
				shared_ptr<QuantExt::IndexCreditDefaultSwap> cds =
						castTo<QuantExt::IndexCreditDefaultSwap>(swap, "IndexCreditDefaultSwap");
				libraryObject_ = InstPtr(new QuantExt::IndexCdsOption(cds, exercise, strike, strikeTypeFor(strikeType),
																															settlementType, tradeDateNotional, realisedFep,
																															indexTerm));
		}

		QleMakeCreditDefaultSwap::QleMakeCreditDefaultSwap(const QleCProps& properties, const QuantLib::Date& termDate,
																											 QuantLib::Real couponRate, QuantLib::Real upfrontRate,
																											 QuantLib::Protection::Side side, QuantLib::Real nominal,
																											 const QuantLib::Period& couponTenor,
																											 const QuantLib::DayCounter& dayCounter, bool settlesAccrual,
																											 bool paysAtDefaultTime, bool rebatesAccrual, bool permanent)
		: Instrument(properties, permanent) {
				shared_ptr<QuantLib::CreditDefaultSwap> cds = QuantExt::MakeCreditDefaultSwap(termDate, couponRate)
																													.withUpfrontRate(upfrontRate)
																													.withSide(side)
																													.withNominal(nominal)
																													.withCouponTenor(couponTenor)
																													.withDayCounter(dayCounter)
																													.withSettlesAccrual(settlesAccrual)
																													.withPaysAtDefaultTime(paysAtDefaultTime)
																													.withRebatesAccrual(rebatesAccrual);
				libraryObject_ = cds;
		}

		QleMakeCreditDefaultSwapTenor::QleMakeCreditDefaultSwapTenor(const QleCProps& properties, const QuantLib::Period& tenor,
				QuantLib::Real couponRate, QuantLib::Real upfrontRate, QuantLib::Protection::Side side, QuantLib::Real nominal,
				const QuantLib::Period& couponTenor, const QuantLib::DayCounter& dayCounter, bool settlesAccrual,
				bool paysAtDefaultTime, bool rebatesAccrual, bool permanent)
		: Instrument(properties, permanent) {
				shared_ptr<QuantLib::CreditDefaultSwap> cds = QuantExt::MakeCreditDefaultSwap(tenor, couponRate)
						.withUpfrontRate(upfrontRate)
						.withSide(side)
						.withNominal(nominal)
						.withCouponTenor(couponTenor)
						.withDayCounter(dayCounter)
						.withSettlesAccrual(settlesAccrual)
						.withPaysAtDefaultTime(paysAtDefaultTime)
						.withRebatesAccrual(rebatesAccrual);
				libraryObject_ = cds;
		}

		QleCreditLinkedSwap::QleCreditLinkedSwap(const QleCProps& properties, const std::vector<shared_ptr<Leg> >& legs,
																						 const std::vector<bool>& legPayers,
																						 const std::vector<std::string>& legTypes, bool settlesAccrual,
																						 QuantLib::Real fixedRecoveryRate, const std::string& defaultPaymentTime,
																						 const QuantLib::Currency& currency, bool permanent)
		: Instrument(properties, permanent) {
				QL_REQUIRE(legs.size() == legPayers.size() && legs.size() == legTypes.size(),
									 "legs, payers and leg types must have the same size");
				std::vector<QuantLib::Leg> qlLegs;
				std::vector<QuantExt::CreditLinkedSwap::LegType> types;
				for (QuantLib::Size i = 0; i < legs.size(); ++i) {
						shared_ptr<QuantLib::Leg> l;
						legs[i]->getLibraryObject(l);
						qlLegs.push_back(*l);
						types.push_back(legTypeFor(legTypes[i]));
				}
				libraryObject_ = InstPtr(new QuantExt::CreditLinkedSwap(qlLegs, legPayers, types, settlesAccrual,
																																fixedRecoveryRate,
																																paymentTimeFor(defaultPaymentTime), currency));
		}

		QleCreditBasket::QleCreditBasket(const QleCProps& properties, const QuantLib::Date& refDate,
				const std::vector<std::string>& names, const std::vector<QuantLib::Real>& notionals,
				const std::vector<QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure> >& curves,
				QuantLib::Real attachment, QuantLib::Real detachment, bool permanent)
		: ObjectHandler::LibraryObject<QuantExt::Basket>(properties, permanent) {
				QL_REQUIRE(names.size() == curves.size() && names.size() == notionals.size(),
									 "names, notionals and default curves must have the same size");
				shared_ptr<QuantLib::Pool> pool(new QuantLib::Pool());
				for (QuantLib::Size i = 0; i < names.size(); ++i) {
						QuantLib::DefaultProbKey key = QuantLib::NorthAmericaCorpDefaultKey(
								QuantLib::EURCurrency(), QuantLib::SeniorSec, QuantLib::Period(), 1.0);
						std::vector<std::pair<QuantLib::DefaultProbKey,
								QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure> > > probs(
								1, std::make_pair(key, curves[i]));
						QuantLib::Issuer issuer(probs, QuantLib::DefaultEventSet());
						pool->add(names[i], issuer, key);
				}
				libraryObject_ = shared_ptr<QuantExt::Basket>(
						new QuantExt::Basket(refDate, names, notionals, pool, attachment, detachment));
		}

		QleGaussianLHPLossModel::QleGaussianLHPLossModel(const QleCProps& properties,
				const QuantLib::Handle<QuantLib::Quote>& correlation, const std::vector<QuantLib::Real>& recoveryRates,
				bool permanent)
		: QleLossModel(properties, permanent) {
				libraryObject_ = shared_ptr<QuantExt::DefaultLossModel>(
						new QuantExt::GaussianLHPLossModel(correlation, recoveryRates));
		}

		QleGaussPoolLossModel::QleGaussPoolLossModel(const QleCProps& properties,
				const QuantLib::Handle<QuantLib::Quote>& correlation, const std::vector<QuantLib::Real>& recoveryRates,
				bool homogeneous, QuantLib::Size buckets, QuantLib::Real max, QuantLib::Real min, QuantLib::Size steps,
				bool useQuadrature, bool permanent)
		: QleLossModel(properties, permanent) {
				std::vector<std::vector<QuantLib::Real> > grids, probs;
				for (QuantLib::Size i = 0; i < recoveryRates.size(); ++i) {
						grids.push_back(std::vector<QuantLib::Real>(1, recoveryRates[i]));
						probs.push_back(std::vector<QuantLib::Real>(1, 1.0));
				}
				shared_ptr<QuantExt::ExtendedGaussianConstantLossLM> lm(new QuantExt::ExtendedGaussianConstantLossLM(
						correlation, recoveryRates, probs, grids, QuantLib::LatentModelIntegrationType::GaussianQuadrature,
						recoveryRates.size(), QuantLib::GaussianCopulaPolicy::initTraits(), false));
				libraryObject_ = shared_ptr<QuantExt::DefaultLossModel>(
						new QuantExt::GaussPoolLossModel(homogeneous, lm, buckets, max, min, steps, useQuadrature, false));
		}

		QleSyntheticCDO::QleSyntheticCDO(const QleCProps& properties, const shared_ptr<QleCreditBasket>& basket,
				QuantLib::Protection::Side side, const shared_ptr<QuantLib::Schedule>& schedule, QuantLib::Rate upfrontRate,
				QuantLib::Rate runningRate, const QuantLib::DayCounter& dayCounter,
				QuantLib::BusinessDayConvention paymentConvention, bool settlesAccrual,
				const std::string& protectionPaymentTime, const QuantLib::Date& protectionStart,
				const QuantLib::Date& upfrontDate, QuantLib::Real recoveryRate, bool permanent)
		: Instrument(properties, permanent) {
				shared_ptr<QuantExt::Basket> b;
				basket->getLibraryObject(b);
				libraryObject_ = InstPtr(new QuantExt::SyntheticCDO(b, side, *schedule, upfrontRate, runningRate, dayCounter,
						paymentConvention, settlesAccrual, paymentTimeFor(protectionPaymentTime), protectionStart, upfrontDate,
						QuantLib::ext::nullopt, recoveryRate));
		}

		QleIndexCdsTrancheEngine::QleIndexCdsTrancheEngine(const QleCProps& properties,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve, bool permanent)
		: PricingEngine(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::PricingEngine>(new QuantExt::IndexCdsTrancheEngine(discountCurve));
		}

		QleMidPointCDOEngine::QleMidPointCDOEngine(const QleCProps& properties,
				const QuantLib::Handle<QuantLib::YieldTermStructure>& discountCurve, bool permanent)
		: PricingEngine(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::PricingEngine>(new QuantExt::MidPointCDOEngine(discountCurve));
		}

		QleBilinearBaseCorrelationCurve::QleBilinearBaseCorrelationCurve(const QleCProps& properties,
				QuantLib::Natural settlementDays, const QuantLib::Calendar& calendar,
				QuantLib::BusinessDayConvention convention, const std::vector<QuantLib::Period>& tenors,
				const std::vector<QuantLib::Real>& detachmentPoints,
				const std::vector<std::vector<QuantLib::Handle<QuantLib::Quote> > >& correlations,
				const QuantLib::DayCounter& dayCounter, bool permanent)
		: CorrelationTermStructure(properties, permanent) {
				libraryObject_ = shared_ptr<QuantLib::Extrapolator>(new QuantExt::BilinearBaseCorrelationCurve(
						settlementDays, calendar, convention, tenors, detachmentPoints, correlations, dayCounter));
		}

		QleBaseCorrelationQuote::QleBaseCorrelationQuote(const QleCProps& properties,
				const QuantLib::Handle<QuantExt::CorrelationTermStructure>& baseCorrelation, const QuantLib::Period& term,
				QuantLib::Real lossLevel, bool extrapolate, bool permanent)
		: Quote(properties, permanent) {
				shared_ptr<QuantExt::BaseCorrelationTermStructure> bc =
						boost::dynamic_pointer_cast<QuantExt::BaseCorrelationTermStructure>(baseCorrelation.currentLink());
				QL_REQUIRE(bc, "correlation term structure is not a base correlation curve");
				libraryObject_ = shared_ptr<QuantLib::Quote>(new QuantExt::BaseCorrelationQuote(
						QuantLib::Handle<QuantExt::BaseCorrelationTermStructure>(bc), term, lossLevel, extrapolate));
		}

		namespace {
				shared_ptr<QuantExt::Basket> basketOf(const shared_ptr<QleCreditBasket>& basket) {
						shared_ptr<QuantExt::Basket> b;
						basket->getLibraryObject(b);
						return b;
				}
		}

		bool qleCreditBasketSetLossModel(const shared_ptr<QleCreditBasket>& basket, const shared_ptr<QleLossModel>& model) {
				shared_ptr<QuantExt::DefaultLossModel> m;
				model->getLibraryObject(m);
				basketOf(basket)->setLossModel(m);
				return true;
		}

		QuantLib::Real qleCreditBasketExpectedTrancheLoss(const shared_ptr<QleCreditBasket>& basket,
				const QuantLib::Date& date) {
				return basketOf(basket)->expectedTrancheLoss(date);
		}

		QuantLib::Real qleCreditBasketTrancheNotional(const shared_ptr<QleCreditBasket>& basket) {
				return basketOf(basket)->trancheNotional();
		}

		QuantLib::Real qleCreditBasketCorrelation(const shared_ptr<QleCreditBasket>& basket) {
				return basketOf(basket)->correlation();
		}

		QuantLib::Real qleSyntheticCDOFairPremium(const shared_ptr<QuantLib::Instrument>& cdo) {
				return castTo<QuantExt::SyntheticCDO>(cdo, "SyntheticCDO")->fairPremium();
		}

		QuantLib::Real qleSyntheticCDOProtectionLegNPV(const shared_ptr<QuantLib::Instrument>& cdo) {
				return castTo<QuantExt::SyntheticCDO>(cdo, "SyntheticCDO")->protectionLegNPV();
		}

		QuantLib::Real qleSyntheticCDOPremiumLegNPV(const shared_ptr<QuantLib::Instrument>& cdo) {
				return castTo<QuantExt::SyntheticCDO>(cdo, "SyntheticCDO")->premiumLegNPV();
		}

		std::vector<QuantLib::Real> qleCdsOptionUnderlyingSpread(const shared_ptr<QuantLib::Instrument>& option) {
				return std::vector<QuantLib::Real>(
						1, castTo<QuantExt::CdsOption>(option, "QuantExt CdsOption")->underlyingSwap()->runningSpread());
		}

		std::vector<QuantLib::Real> qleIndexCdsUnderlyingNotionals(const shared_ptr<QuantLib::Instrument>& swap) {
				return castTo<QuantExt::IndexCreditDefaultSwap>(swap, "IndexCreditDefaultSwap")->underlyingNotionals();
		}

		std::vector<QuantLib::Real> qleIndexCdsOptionUnderlyingNotional(const shared_ptr<QuantLib::Instrument>& option) {
				return std::vector<QuantLib::Real>(
						1, castTo<QuantExt::IndexCdsOption>(option, "IndexCdsOption")->underlyingSwap()->notional());
		}

		std::vector<QuantLib::Date> qleCreditLinkedSwapMaturity(const shared_ptr<QuantLib::Instrument>& swap) {
				return std::vector<QuantLib::Date>(
						1, castTo<QuantExt::CreditLinkedSwap>(swap, "CreditLinkedSwap")->maturity());
		}

}
