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

#ifndef qla_qle_pricecurves_hpp
#define qla_qle_pricecurves_hpp

#include <qlo/termstructures.hpp>
#include <qlo/quote.hpp>

#include <ql/handle.hpp>
#include <ql/quote.hpp>
#include <ql/currency.hpp>
#include <ql/time/date.hpp>
#include <ql/time/calendar.hpp>
#include <ql/time/daycounter.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <qle/termstructures/correlationtermstructure.hpp>
#include <qle/termstructures/pricetermstructure.hpp>

#include <string>
#include <vector>
#include <qle/termstructures/dynamicstype.hpp>

namespace QuantLibAddin {

		OH_OBJ_CLASS(PriceTermStructure, TermStructure);

		typedef QuantLib::Handle<QuantExt::CorrelationTermStructure> QleCorrHandle;
		typedef QuantLib::Handle<QuantExt::PriceTermStructure> QlePriceHandle;
		typedef QuantLib::Handle<QuantLib::YieldTermStructure> QleYtsHandle;
		typedef QuantLib::Handle<QuantLib::Quote> QleQuoteHandle;
		typedef boost::shared_ptr<ObjectHandler::ValueObject> QleProps;

		// correlation

		class QleFlatCorrelation : public CorrelationTermStructure {
			public:
				QleFlatCorrelation(const QleProps& properties, const QuantLib::Date& referenceDate,
						const QleQuoteHandle& correlation, const QuantLib::DayCounter& dayCounter, bool permanent);
		};

		class QleFlatCorrelationSettlementDays : public CorrelationTermStructure {
			public:
				QleFlatCorrelationSettlementDays(const QleProps& properties, QuantLib::Natural settlementDays,
						const QuantLib::Calendar& calendar, const QleQuoteHandle& correlation, const QuantLib::DayCounter& dayCounter,
						bool permanent);
		};

		class QleInterpolatedCorrelationCurve : public CorrelationTermStructure {
			public:
				QleInterpolatedCorrelationCurve(const QleProps& properties, const std::vector<QuantLib::Date>& dates,
						const std::vector<QleQuoteHandle>& correlations, const QuantLib::DayCounter& dayCounter,
						const QuantLib::Calendar& calendar, const std::string& interpolation, bool permanent);
		};

		class QleSpreadedCorrelationCurve : public CorrelationTermStructure {
			public:
				QleSpreadedCorrelationCurve(const QleProps& properties, const QleCorrHandle& reference,
						const std::vector<QuantLib::Date>& dates, const std::vector<QleQuoteHandle>& spreads,
						bool useAtmReferenceOnly, bool permanent);
		};

		class QleNegativeCorrelation : public CorrelationTermStructure {
			public:
				QleNegativeCorrelation(const QleProps& properties, const QleCorrHandle& source, bool permanent);
		};

		class QleCorrelationValue : public Quote {
			public:
				QleCorrelationValue(const QleProps& properties, const QleCorrHandle& correlation,
						const QuantLib::Date& date, QuantLib::Real strike, bool permanent);
		};

		std::vector<QuantLib::Real> qleCorrelationTSCorrelation(const QleCorrHandle& correlation,
				const std::vector<QuantLib::Date>& dates, QuantLib::Real strike, bool extrapolate);

		// price curves

		class QleInterpolatedPriceCurve : public PriceTermStructure {
			public:
				QleInterpolatedPriceCurve(const QleProps& properties, const QuantLib::Date& referenceDate,
						const std::vector<QuantLib::Date>& dates, const std::vector<QleQuoteHandle>& prices,
						const QuantLib::DayCounter& dayCounter, const QuantLib::Currency& currency,
						const std::string& interpolation, bool permanent);
		};

		class QleSpreadedPriceTermStructure : public PriceTermStructure {
			public:
				QleSpreadedPriceTermStructure(const QleProps& properties, const QlePriceHandle& reference,
						const std::vector<QuantLib::Date>& dates, const std::vector<QleQuoteHandle>& spreads,
						QuantExt::PriceCurveRollDown rollDown, const std::string& interpolation, bool permanent);
		};

		class QleCrossCurrencyPriceTermStructure : public PriceTermStructure {
			public:
				QleCrossCurrencyPriceTermStructure(const QleProps& properties, const QuantLib::Date& referenceDate,
						const QlePriceHandle& basePrice, const QleQuoteHandle& fxSpot, const QleYtsHandle& baseYts,
						const QleYtsHandle& yts, const QuantLib::Currency& currency, bool permanent);
		};

		class QlePriceTermStructureAdapter : public YieldTermStructure {
			public:
				QlePriceTermStructureAdapter(const QleProps& properties, const QlePriceHandle& priceCurve,
						const QleYtsHandle& discount, QuantLib::Natural spotDays,
						const QuantLib::Calendar& spotCalendar, bool permanent);
		};

		class QleCrossCurrencyPriceTermStructureSettlementDays : public PriceTermStructure {
			public:
				QleCrossCurrencyPriceTermStructureSettlementDays(const QleProps& properties, QuantLib::Natural settlementDays,
						const QlePriceHandle& basePrice, const QleQuoteHandle& fxSpot, const QleYtsHandle& baseYts,
						const QleYtsHandle& yts, const QuantLib::Currency& currency, bool permanent);
		};

		class QlePriceTermStructureAdapterSpotQuote : public YieldTermStructure {
			public:
				QlePriceTermStructureAdapterSpotQuote(const QleProps& properties, const QlePriceHandle& priceCurve,
						const QleYtsHandle& discount, const QleQuoteHandle& spotQuote, bool permanent);
		};

		class QleDerivedPriceQuote : public Quote {
			public:
				QleDerivedPriceQuote(const QleProps& properties, const QlePriceHandle& priceCurve,
						const QuantLib::Date& date, bool permanent);
		};

		std::vector<QuantLib::Real> qlePriceTSPrice(const QlePriceHandle& priceCurve,
				const std::vector<QuantLib::Date>& dates, bool extrapolate);

}

#endif
