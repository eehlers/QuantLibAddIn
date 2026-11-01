/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#if defined(HAVE_CONFIG_H)
		#include <qlo/config.hpp>
#endif

#include <qlo/qle/calendars.hpp>
#include <qlo/enumerations/factories/calendarfactory.hpp>

#include <oh/enumerations/typefactory.hpp>
#include <oh/exception.hpp>
#include <ql/math/rounding.hpp>
#include <qle/calendars/amendedcalendar.hpp>
#include <qle/currencies/configurablecurrency.hpp>

#include <boost/algorithm/string/case_conv.hpp>
#include <map>
#include <set>

namespace QuantLibAddin {

		std::string amendedCalendar(const QuantLib::Calendar& baseCalendar, const std::string& name) {
				OH_REQUIRE(!name.empty(), "amended calendar name must not be empty");
				static std::map<std::string, std::string> amended;
				ObjectHandler::Create<QuantLib::Calendar> create;
				std::map<std::string, std::string>::const_iterator i = amended.find(name);
				if (i != amended.end()) {
						OH_REQUIRE(i->second == baseCalendar.name(),
								"amended calendar '" << name << "' is already registered with base calendar " << i->second);
						return name;
				}
				OH_REQUIRE(!create.checkType(name),
						"a calendar with the name '" << name << "' is already registered");
				create.registerType(name, new QuantExt::AmendedCalendar(baseCalendar, name));
				amended[name] = baseCalendar.name();
				return name;
		}

		std::string configurableCurrency(
						const std::string& name,
						const std::string& code,
						QuantLib::Integer numericCode,
						const std::string& symbol,
						const std::string& fractionSymbol,
						QuantLib::Integer fractionsPerUnit,
						QuantLib::Integer roundingPrecision,
						QuantExt::ConfigurableCurrency::Type currencyType) {
				OH_REQUIRE(!code.empty(), "currency code must not be empty");
				QuantLib::Rounding rounding = roundingPrecision < 0 ?
						QuantLib::Rounding() : QuantLib::Rounding(QuantLib::ClosestRounding(roundingPrecision));
				ObjectHandler::Create<QuantLib::Currency> create;
				create.registerType(code, new QuantExt::ConfigurableCurrency(
						name, code, numericCode, symbol, fractionSymbol, fractionsPerUnit,
						rounding, std::set<std::string>(), currencyType));
				return code;
		}

}
