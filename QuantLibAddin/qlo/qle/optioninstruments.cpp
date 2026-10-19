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

#include <qlo/qle/optioninstruments.hpp>

#include <ql/time/schedule.hpp>
#include <ql/instruments/payoffs.hpp>
#include <ql/instruments/swap.hpp>
#include <ql/exercise.hpp>
#include <qle/instruments/cashsettledamericanoption.hpp>
#include <qle/instruments/cliquetoption.hpp>
#include <qle/instruments/outperformanceoption.hpp>
#include <qle/instruments/genericswaption.hpp>
#include <qle/instruments/multilegoption.hpp>
#include <qle/instruments/pairwisevarianceswap.hpp>
#include <qle/instruments/rebatedexercise.hpp>

#include <set>

using boost::shared_ptr;

namespace QuantLibAddin {

		namespace {
				typedef shared_ptr<QuantLib::Instrument> InstPtr;
				template <class T> shared_ptr<T> castTo(const InstPtr& p, const char* what) {
						shared_ptr<T> r = boost::dynamic_pointer_cast<T>(p);
						QL_REQUIRE(r, "instrument is not a " << what);
						return r;
				}
				QuantLib::Settlement::Method methodFor(QuantLib::Settlement::Type t) {
						return t == QuantLib::Settlement::Physical ? QuantLib::Settlement::PhysicalOTC
																											 : QuantLib::Settlement::ParYieldCurve;
				}
				shared_ptr<QuantExt::RebatedExercise> rebated(const shared_ptr<QuantLib::Exercise>& e) {
						shared_ptr<QuantExt::RebatedExercise> r = boost::dynamic_pointer_cast<QuantExt::RebatedExercise>(e);
						QL_REQUIRE(r, "exercise is not a RebatedExercise");
						return r;
				}
		}

		QleCashSettledAmericanOptionLag::QleCashSettledAmericanOptionLag(const QleOProps& properties, QuantLib::Option::Type type, QuantLib::Real strike,
				const QuantLib::Date& expiryDate, QuantLib::Natural paymentLag, const QuantLib::Calendar& paymentCalendar, QuantLib::BusinessDayConvention paymentConvention, bool automaticExercise, bool exercised, QuantLib::Real priceAtExercise, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CashSettledAmericanOption(type, strike, expiryDate, paymentLag, paymentCalendar, paymentConvention,
						automaticExercise, nullptr, exercised, priceAtExercise));
		}

		QleCashSettledAmericanOptionDigital::QleCashSettledAmericanOptionDigital(const QleOProps& properties, QuantLib::Option::Type type, QuantLib::Real strike,
				QuantLib::Real cashPayoff, const QuantLib::Date& expiryDate, const QuantLib::Date& paymentDate, bool automaticExercise, bool exercised, QuantLib::Real priceAtExercise, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CashSettledAmericanOption(type, strike, cashPayoff, expiryDate, paymentDate, automaticExercise, nullptr,
						exercised, priceAtExercise));
		}

		QleCashSettledAmericanOption::QleCashSettledAmericanOption(const QleOProps& properties, QuantLib::Option::Type type,
																															 QuantLib::Real strike, const QuantLib::Date& expiryDate,
																															 const QuantLib::Date& paymentDate,
																															 bool automaticExercise, bool exercised,
																															 QuantLib::Real priceAtExercise, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::CashSettledAmericanOption(
						type, strike, expiryDate, paymentDate, automaticExercise, nullptr, exercised, priceAtExercise));
		}

		QleCliquetOption::QleCliquetOption(const QleOProps& properties,
																			 const shared_ptr<QuantLib::StrikedTypePayoff>& stPayoff,
																			 const shared_ptr<QuantLib::Exercise>& maturity,
																			 const std::vector<QuantLib::Date>& valuationDates,
																			 const QuantLib::Date& paymentDate, QuantLib::Real notional,
																			 QuantLib::Position::Type longShort, QuantLib::Real localCap,
																			 QuantLib::Real localFloor, QuantLib::Real globalCap,
																			 QuantLib::Real globalFloor, bool permanent)
		: Instrument(properties, permanent) {
				shared_ptr<QuantLib::PercentageStrikePayoff> payoff =
						boost::dynamic_pointer_cast<QuantLib::PercentageStrikePayoff>(stPayoff);
				QL_REQUIRE(payoff, "payoff must be a PercentageStrikePayoff");
				shared_ptr<QuantLib::EuropeanExercise> e = boost::dynamic_pointer_cast<QuantLib::EuropeanExercise>(maturity);
				QL_REQUIRE(e, "maturity must be a EuropeanExercise");
				std::set<QuantLib::Date> dates(valuationDates.begin(), valuationDates.end());
				libraryObject_ = InstPtr(new QuantExt::CliquetOption(payoff, e, dates, paymentDate, notional, longShort,
																														 localCap, localFloor, globalCap, globalFloor));
		}

		QleOutperformanceOption::QleOutperformanceOption(const QleOProps& properties,
																										 const shared_ptr<QuantLib::Exercise>& exercise,
																										 QuantLib::Option::Type optionType, QuantLib::Real strikeReturn,
																										 QuantLib::Real initialValue1, QuantLib::Real initialValue2,
																										 QuantLib::Real notional, QuantLib::Real knockInPrice,
																										 QuantLib::Real knockOutPrice, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::OutperformanceOption(exercise, optionType, strikeReturn, initialValue1,
																																		initialValue2, notional, knockInPrice,
																																		knockOutPrice));
		}

		QleGenericSwaption::QleGenericSwaption(const QleOProps& properties, const shared_ptr<QuantLib::Swap>& swap,
																					 const shared_ptr<QuantLib::Exercise>& exercise,
																					 QuantLib::Settlement::Type delivery, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::GenericSwaption(swap, exercise, delivery, methodFor(delivery)));
		}

		QleMultiLegOption::QleMultiLegOption(const QleOProps& properties, const std::vector<shared_ptr<Leg> >& legPtrs,
																				 const std::vector<bool>& payer,
																				 const std::vector<QuantLib::Currency>& currencies,
																				 const shared_ptr<QuantLib::Exercise>& exercise,
																				 QuantLib::Settlement::Type settlementType, bool permanent)
		: Instrument(properties, permanent) {
				QL_REQUIRE(legPtrs.size() == payer.size() && legPtrs.size() == currencies.size(),
									 "Legs (" << legPtrs.size() << "), Payer (" << payer.size() << ") and Currencies ("
														<< currencies.size() << ") must have the same size");
				std::vector<QuantLib::Leg> legs(legPtrs.size());
				shared_ptr<QuantLib::Leg> qlLeg;
				for (QuantLib::Size i = 0; i < legPtrs.size(); ++i) {
						legPtrs[i]->getLibraryObject(qlLeg);
						legs[i] = *qlLeg;
				}
				libraryObject_ = InstPtr(new QuantExt::MultiLegOption(legs, payer, currencies, exercise, settlementType,
																															methodFor(settlementType)));
		}

		QlePairwiseVarianceSwap::QlePairwiseVarianceSwap(
				const QleOProps& properties, QuantLib::Position::Type position, QuantLib::Real strike1, QuantLib::Real strike2,
				QuantLib::Real basketStrike, QuantLib::Real notional1, QuantLib::Real notional2, QuantLib::Real basketNotional,
				QuantLib::Real cap, QuantLib::Real floor, QuantLib::Real payoffLimit, QuantLib::Integer accrualLag,
				const shared_ptr<QuantLib::Schedule>& valuationSchedule,
				const shared_ptr<QuantLib::Schedule>& laggedValuationSchedule, const QuantLib::Date& settlementDate,
				bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::PairwiseVarianceSwap(
						position, strike1, strike2, basketStrike, notional1, notional2, basketNotional, cap, floor, payoffLimit,
						accrualLag, *valuationSchedule, *laggedValuationSchedule, settlementDate));
		}

		QleRebatedExercise::QleRebatedExercise(const QleOProps& properties, const shared_ptr<QuantLib::Exercise>& exercise,
																					 const std::vector<QuantLib::Real>& rebates,
																					 QuantLib::Natural rebateSettlementDays,
																					 const QuantLib::Calendar& rebatePaymentCalendar,
																					 QuantLib::BusinessDayConvention rebatePaymentConvention, bool permanent)
		: Exercise(properties, permanent) {
				if (rebates.size() == 1)
						libraryObject_ = shared_ptr<QuantLib::Exercise>(new QuantExt::RebatedExercise(
								*exercise, rebates[0], rebateSettlementDays, rebatePaymentCalendar, rebatePaymentConvention));
				else
						libraryObject_ = shared_ptr<QuantLib::Exercise>(new QuantExt::RebatedExercise(
								*exercise, rebates, rebateSettlementDays, rebatePaymentCalendar, rebatePaymentConvention));
		}

		std::vector<QuantLib::Real> qleRebatedExerciseRebates(const shared_ptr<QuantLib::Exercise>& exercise) {
				shared_ptr<QuantExt::RebatedExercise> r = rebated(exercise);
				std::vector<QuantLib::Real> v;
				for (QuantLib::Size i = 0; i < r->dates().size(); ++i)
						v.push_back(r->rebate(i));
				return v;
		}

		std::vector<QuantLib::Date> qleRebatedExercisePaymentDates(const shared_ptr<QuantLib::Exercise>& exercise) {
				shared_ptr<QuantExt::RebatedExercise> r = rebated(exercise);
				std::vector<QuantLib::Date> v;
				for (QuantLib::Size i = 0; i < r->dates().size(); ++i)
						v.push_back(r->rebatePaymentDate(i));
				return v;
		}

		QuantLib::Date qleRebatedExercisePaymentDate(const shared_ptr<QuantLib::Exercise>& exercise,
				const QuantLib::Date& exerciseDate) {
				return rebated(exercise)->rebatePaymentDate(exerciseDate);
		}

		std::vector<QuantLib::Date> qleCliquetValuationDates(const InstPtr& option) {
				const std::set<QuantLib::Date>& d = castTo<QuantExt::CliquetOption>(option, "CliquetOption")->valuationDates();
				return std::vector<QuantLib::Date>(d.begin(), d.end());
		}

		std::vector<QuantLib::Real> qleOutperformanceOptionData(const InstPtr& option) {
				shared_ptr<QuantExt::OutperformanceOption> o =
						castTo<QuantExt::OutperformanceOption>(option, "OutperformanceOption");
				std::vector<QuantLib::Real> r;
				r.push_back(o->strikeReturn());
				r.push_back(o->initialValue1());
				r.push_back(o->initialValue2());
				r.push_back(o->notional());
				return r;
		}

		std::vector<QuantLib::Date> qleMultiLegOptionMaturityDate(const InstPtr& option) {
				return std::vector<QuantLib::Date>(1, castTo<QuantExt::MultiLegOption>(option, "MultiLegOption")->maturityDate());
		}

		std::vector<QuantLib::Real> qlePairwiseVarianceSwapStrikes(const InstPtr& swap) {
				shared_ptr<QuantExt::PairwiseVarianceSwap> s =
						castTo<QuantExt::PairwiseVarianceSwap>(swap, "PairwiseVarianceSwap");
				std::vector<QuantLib::Real> r;
				r.push_back(s->strike1());
				r.push_back(s->strike2());
				r.push_back(s->basketStrike());
				return r;
		}

}
