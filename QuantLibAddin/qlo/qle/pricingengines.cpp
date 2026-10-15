/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#if defined(HAVE_CONFIG_H)
    #include <qlo/config.hpp>
#endif

#include <qlo/qle/pricingengines.hpp>

#include <qle/pricingengines/discountingcurrencyswapengine.hpp>

namespace QuantLibAddin {

    DiscountingCurrencySwapEngine::DiscountingCurrencySwapEngine(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const std::vector<QuantLib::Handle<QuantLib::YieldTermStructure> >& discountCurves,
            const std::vector<QuantLib::Handle<QuantLib::Quote> >& fxQuotes,
            const std::vector<QuantLib::Currency>& currencies,
            const QuantLib::Currency& npvCurrency,
            bool permanent)
    : PricingEngine(properties, permanent)
    {
        libraryObject_ = boost::shared_ptr<QuantLib::PricingEngine>(
            new QuantExt::DiscountingCurrencySwapEngine(
                discountCurves, fxQuotes, currencies, npvCurrency));
    }

}
