/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#ifndef qla_qle_pricingengines_hpp
#define qla_qle_pricingengines_hpp

#include <qlo/pricingengines.hpp>
#include <ql/currency.hpp>
#include <ql/handle.hpp>
#include <ql/quote.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <vector>

namespace QuantLibAddin {

    class DiscountingCurrencySwapEngine : public PricingEngine {
      public:
        DiscountingCurrencySwapEngine(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const std::vector<QuantLib::Handle<QuantLib::YieldTermStructure> >& discountCurves,
            const std::vector<QuantLib::Handle<QuantLib::Quote> >& fxQuotes,
            const std::vector<QuantLib::Currency>& currencies,
            const QuantLib::Currency& npvCurrency,
            bool permanent);
    };

}

#endif
