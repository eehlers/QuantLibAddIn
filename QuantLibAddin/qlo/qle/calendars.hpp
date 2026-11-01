/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#ifndef qla_qle_calendars_hpp
#define qla_qle_calendars_hpp

#include <ql/time/calendar.hpp>
#include <ql/types.hpp>
#include <string>
#include <qle/currencies/configurablecurrency.hpp>

namespace QuantLibAddin {

		//! Register a QuantExt::AmendedCalendar (a copy of the base calendar with
		//! its own holiday list) under the given name and return the name.
		std::string amendedCalendar(const QuantLib::Calendar& baseCalendar, const std::string& name);

		//! Register a QuantExt::ConfigurableCurrency under its code and return the code.
		std::string configurableCurrency(
				const std::string& name,
				const std::string& code,
				QuantLib::Integer numericCode,
				const std::string& symbol,
				const std::string& fractionSymbol,
				QuantLib::Integer fractionsPerUnit,
				QuantLib::Integer roundingPrecision,
				QuantExt::ConfigurableCurrency::Type currencyType);

}

#endif
