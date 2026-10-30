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

#include <qlo/qle/swapinstruments.hpp>

#include <ql/time/schedule.hpp>
#include <ql/indexes/iborindex.hpp>
#include <ql/quotes/simplequote.hpp>
#include <qle/instruments/flexiswap.hpp>
#include <qle/instruments/balanceguaranteedswap.hpp>
#include <qle/instruments/riskparticipationagreement_tlock.hpp>
#include <qle/instruments/riskparticipationagreement.hpp>
#include <qle/instruments/multiccycompositeinstrument.hpp>
#include <qle/instruments/makeaverageois.hpp>
#include <qle/instruments/makeoiscapfloor.hpp>

using boost::shared_ptr;

namespace QuantLibAddin {

		namespace {
				typedef shared_ptr<QuantLib::Instrument> InstPtr;
				template <class T> shared_ptr<T> castTo(const InstPtr& p, const char* what) {
						shared_ptr<T> r = boost::dynamic_pointer_cast<T>(p);
						QL_REQUIRE(r, "instrument is not a " << what);
						return r;
				}
				std::vector<QuantLib::Real> expand(const std::vector<QuantLib::Real>& v, QuantLib::Size n, QuantLib::Real dflt,
																					 const char* what) {
						if (v.empty())
								return std::vector<QuantLib::Real>(n, dflt);
						if (v.size() == 1)
								return std::vector<QuantLib::Real>(n, v[0]);
						QL_REQUIRE(v.size() == n, what << " has size " << v.size() << ", expected 1 or " << n);
						return v;
				}
				// Excel cannot express Null<Real> inside an array, so an omitted cap/floor vector means none
				std::vector<QuantLib::Real> nullIfOmitted(const std::vector<QuantLib::Real>& v, QuantLib::Size n) {
						return v.empty() ? std::vector<QuantLib::Real>(n, QuantLib::Null<QuantLib::Real>()) : v;
				}
				std::vector<QuantLib::Leg> toLegs(const std::vector<shared_ptr<Leg> >& legs) {
						std::vector<QuantLib::Leg> r;
						for (QuantLib::Size i = 0; i < legs.size(); ++i) {
								shared_ptr<QuantLib::Leg> l;
								legs[i]->getLibraryObject(l);
								r.push_back(*l);
						}
						return r;
				}
		}

		QleFlexiSwap::QleFlexiSwap(const QleSProps& properties, QuantLib::VanillaSwap::Type type,
													 const std::vector<QuantLib::Real>& fixedNominal,
													 const std::vector<QuantLib::Real>& floatingNominal,
													 const shared_ptr<QuantLib::Schedule>& fixedSchedule,
													 const std::vector<QuantLib::Real>& fixedRate, const QuantLib::DayCounter& fixedDayCount,
													 const shared_ptr<QuantLib::Schedule>& floatingSchedule,
													 const shared_ptr<QuantLib::IborIndex>& iborIndex,
													 const std::vector<QuantLib::Real>& gearing, const std::vector<QuantLib::Real>& spread,
													 const std::vector<QuantLib::Real>& cappedRate, const std::vector<QuantLib::Real>& flooredRate,
													 const QuantLib::DayCounter& floatingDayCount,
													 const std::vector<QuantLib::Real>& lowerNotionalBound,
													 QuantLib::Position::Type optionPosition, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::FlexiSwap(
						type, fixedNominal, floatingNominal, *fixedSchedule, fixedRate, fixedDayCount, *floatingSchedule, iborIndex,
						gearing, spread, nullIfOmitted(cappedRate, floatingNominal.size()),
						nullIfOmitted(flooredRate, floatingNominal.size()), floatingDayCount, lowerNotionalBound, optionPosition));
		}

		QleBalanceGuaranteedSwap::QleBalanceGuaranteedSwap(
				const QleSProps& properties, QuantLib::VanillaSwap::Type type, const QuantLib::Matrix& trancheNominals,
				const shared_ptr<QuantLib::Schedule>& nominalSchedule, QuantLib::Natural referencedTranche,
				const shared_ptr<QuantLib::Schedule>& fixedSchedule, const std::vector<QuantLib::Real>& fixedRate,
				const QuantLib::DayCounter& fixedDayCount, const shared_ptr<QuantLib::Schedule>& floatingSchedule,
				const shared_ptr<QuantLib::IborIndex>& iborIndex, const std::vector<QuantLib::Real>& gearing,
				const std::vector<QuantLib::Real>& spread, const std::vector<QuantLib::Real>& cappedRate,
				const std::vector<QuantLib::Real>& flooredRate, const QuantLib::DayCounter& floatingDayCount, bool permanent)
		: Instrument(properties, permanent) {
				std::vector<std::vector<QuantLib::Real> > tn(trancheNominals.rows());
				for (QuantLib::Size i = 0; i < trancheNominals.rows(); ++i)
						tn[i] = std::vector<QuantLib::Real>(trancheNominals.row_begin(i), trancheNominals.row_end(i));
				libraryObject_ = InstPtr(new QuantExt::BalanceGuaranteedSwap(
						type, tn, *nominalSchedule, referencedTranche, *fixedSchedule, fixedRate, fixedDayCount, *floatingSchedule,
						iborIndex, gearing, spread, nullIfOmitted(cappedRate, floatingSchedule->size() - 1),
						nullIfOmitted(flooredRate, floatingSchedule->size() - 1), floatingDayCount));
		}

		QleRiskParticipationAgreement::QleRiskParticipationAgreement(
				const QleSProps& properties, const std::vector<shared_ptr<Leg> >& underlying,
				const std::vector<bool>& underlyingPayer, const std::vector<std::string>& underlyingCcys,
				const std::vector<shared_ptr<Leg> >& protectionFee, bool protectionFeePayer,
				const std::vector<std::string>& protectionFeeCcys, QuantLib::Real participationRate,
				const QuantLib::Date& protectionStart, const QuantLib::Date& protectionEnd, bool settlesAccrual,
				QuantLib::Real fixedRecoveryRate, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::RiskParticipationAgreement(
						toLegs(underlying), underlyingPayer, underlyingCcys, toLegs(protectionFee), protectionFeePayer,
						protectionFeeCcys, participationRate, protectionStart, protectionEnd, settlesAccrual, fixedRecoveryRate));
		}

		QleRiskParticipationAgreementTLock::QleRiskParticipationAgreementTLock(
				const QleSProps& properties, const boost::shared_ptr<QuantLib::Bond>& bond, QuantLib::Real bondNotional,
				bool payer, QuantLib::Real referenceRate, const QuantLib::DayCounter& dayCounter, const QuantLib::Date& terminationDate,
				const QuantLib::Date& paymentDate, const std::vector<boost::shared_ptr<Leg> >& protectionFee, bool protectionFeePayer,
				const std::vector<std::string>& protectionFeeCcys, QuantLib::Real participationRate,
				const QuantLib::Date& protectionStart, const QuantLib::Date& protectionEnd, bool settlesAccrual,
				QuantLib::Real fixedRecoveryRate, bool permanent)
		: Instrument(properties, permanent) {
				libraryObject_ = InstPtr(new QuantExt::RiskParticipationAgreementTLock(
						bond, bondNotional, payer, referenceRate, dayCounter, terminationDate, paymentDate, toLegs(protectionFee),
						protectionFeePayer, protectionFeeCcys, participationRate, protectionStart, protectionEnd, settlesAccrual,
						fixedRecoveryRate));
		}

		QleMultiCcyCompositeInstrument::QleMultiCcyCompositeInstrument(
				const QleSProps& properties, const std::vector<shared_ptr<QuantLib::Instrument> >& instruments,
				const std::vector<QuantLib::Real>& multipliers, const std::vector<QuantLib::Real>& fxRates, bool permanent)
		: Instrument(properties, permanent) {
				std::vector<QuantLib::Real> m = expand(multipliers, instruments.size(), 1.0, "Multipliers");
				std::vector<QuantLib::Real> fx = expand(fxRates, instruments.size(), 1.0, "FxRates");
				shared_ptr<QuantExt::MultiCcyCompositeInstrument> c(new QuantExt::MultiCcyCompositeInstrument());
				for (QuantLib::Size i = 0; i < instruments.size(); ++i)
						c->add(instruments[i], m[i],
									 QuantLib::Handle<QuantLib::Quote>(shared_ptr<QuantLib::Quote>(new QuantLib::SimpleQuote(fx[i]))));
				libraryObject_ = c;
		}

		QleMakeAverageOIS::QleMakeAverageOIS(const QleSProps& properties, const QuantLib::Period& swapTenor,
																				 const shared_ptr<QuantLib::OvernightIndex>& overnightIndex,
																				 const QuantLib::Period& onTenor, QuantLib::Rate fixedRate,
																				 const QuantLib::Period& fixedTenor, const QuantLib::DayCounter& fixedDayCounter,
																				 const QuantLib::Period& spotLagTenor, const QuantLib::Period& forwardStart,
																				 bool receiveFixed, QuantLib::Real nominal, bool permanent)
		: Instrument(properties, permanent) {
				shared_ptr<QuantExt::AverageOIS> s = QuantExt::MakeAverageOIS(swapTenor, overnightIndex, onTenor, fixedRate,
																																			fixedTenor, fixedDayCounter, spotLagTenor,
																																			forwardStart)
																								 .receiveFixed(receiveFixed)
																								 .withNominal(nominal);
				libraryObject_ = s;
		}

		QleMakeOISCapFloor::QleMakeOISCapFloor(const QleSProps& properties, QuantLib::CapFloor::Type type,
																					 const QuantLib::Period& tenor,
																					 const shared_ptr<QuantLib::OvernightIndex>& index,
																					 const QuantLib::Period& rateComputationPeriod, QuantLib::Rate strike,
																					 QuantLib::Real nominal, const QuantLib::Date& effectiveDate,
																					 bool permanent)
		: Leg(properties, permanent) {
				QuantExt::MakeOISCapFloor m(type, tenor, index, rateComputationPeriod, strike);
				m.withNominal(nominal);
				if (effectiveDate != QuantLib::Date())
						m.withEffectiveDate(effectiveDate);
				QuantLib::Leg leg = m;
				libraryObject_ = shared_ptr<QuantLib::Leg>(new QuantLib::Leg(leg));
		}

		std::vector<QuantLib::Real> qleFlexiSwapLowerNotionalBound(const shared_ptr<QuantLib::Instrument>& swap) {
				return castTo<QuantExt::FlexiSwap>(swap, "FlexiSwap")->lowerNotionalBound();
		}

		std::vector<QuantLib::Real> qleBalanceGuaranteedSwapTrancheNominals(const shared_ptr<QuantLib::Instrument>& swap,
																																				QuantLib::Natural tranche) {
				const std::vector<std::vector<QuantLib::Real> >& tn =
						castTo<QuantExt::BalanceGuaranteedSwap>(swap, "BalanceGuaranteedSwap")->trancheNominal();
				QL_REQUIRE(tranche < tn.size(), "tranche " << tranche << " out of range, " << tn.size() << " tranches");
				return tn[tranche];
		}

		QuantLib::Real qleBalanceGuaranteedSwapTrancheNominal(const shared_ptr<QuantLib::Instrument>& swap,
				QuantLib::Natural tranche, const QuantLib::Date& d) {
				return castTo<QuantExt::BalanceGuaranteedSwap>(swap, "BalanceGuaranteedSwap")->trancheNominal(tranche, d);
		}

		std::vector<QuantLib::Date> qleRiskParticipationAgreementMaturity(const shared_ptr<QuantLib::Instrument>& rpa) {
				shared_ptr<QuantExt::RiskParticipationAgreement> r =
						castTo<QuantExt::RiskParticipationAgreement>(rpa, "RiskParticipationAgreement");
				std::vector<QuantLib::Date> d;
				d.push_back(r->maturity());
				d.push_back(r->underlyingMaturity());
				return d;
		}

		std::vector<QuantLib::Real> qleMultiCcyCompositeMultipliers(const shared_ptr<QuantLib::Instrument>& composite) {
				std::list<QuantExt::MultiCcyCompositeInstrument::component> c =
						castTo<QuantExt::MultiCcyCompositeInstrument>(composite, "MultiCcyCompositeInstrument")->components();
				std::vector<QuantLib::Real> r;
				for (std::list<QuantExt::MultiCcyCompositeInstrument::component>::const_iterator i = c.begin(); i != c.end(); ++i)
						r.push_back(std::get<1>(*i));
				return r;
		}

		std::vector<QuantLib::Real> qleAverageOISFixedRate(const shared_ptr<QuantLib::Instrument>& swap) {
				shared_ptr<QuantExt::AverageOIS> s = castTo<QuantExt::AverageOIS>(swap, "AverageOIS");
				std::vector<QuantLib::Real> r;
				r.push_back(s->fixedRate());
				r.push_back(s->nominal());
				return r;
		}

}
