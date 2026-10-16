/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

#ifndef qla_qle_iborindexes_hpp
#define qla_qle_iborindexes_hpp

#include <qlo/indexes/iborindex.hpp>
#include <ql/handle.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>
#include <ql/time/period.hpp>

namespace QuantLibAddin {

    class QleUSDAmbor : public IborIndex {
      public:
        QleUSDAmbor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleUSDAmeribor : public OvernightIndex {
      public:
        QleUSDAmeribor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleBOEBaseRateIndex : public OvernightIndex {
      public:
        QleBOEBaseRateIndex(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleBRLCdi : public OvernightIndex {
      public:
        QleBRLCdi(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleCHFSaron : public OvernightIndex {
      public:
        QleCHFSaron(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleCHFTois : public OvernightIndex {
      public:
        QleCHFTois(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleCLPCamara : public OvernightIndex {
      public:
        QleCLPCamara(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleCNHHibor : public IborIndex {
      public:
        QleCNHHibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleCNHShibor : public IborIndex {
      public:
        QleCNHShibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleCNYRepoFix : public IborIndex {
      public:
        QleCNYRepoFix(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleCOPIbr : public OvernightIndex {
      public:
        QleCOPIbr(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleCORRA : public OvernightIndex {
      public:
        QleCORRA(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleCORRATerm : public IborIndex {
      public:
        QleCORRATerm(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleCZKPribor : public IborIndex {
      public:
        QleCZKPribor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleDEMLibor : public IborIndex {
      public:
        QleDEMLibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleDKKCibor : public IborIndex {
      public:
        QleDKKCibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleDKKCita : public OvernightIndex {
      public:
        QleDKKCita(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleDKKOis : public OvernightIndex {
      public:
        QleDKKOis(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleHKDHibor : public IborIndex {
      public:
        QleHKDHibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleHKDHonia : public OvernightIndex {
      public:
        QleHKDHonia(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleHUFBubor : public IborIndex {
      public:
        QleHUFBubor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleIDRIdrfix : public IborIndex {
      public:
        QleIDRIdrfix(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleIDRJibor : public IborIndex {
      public:
        QleIDRJibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleILSTelbor : public IborIndex {
      public:
        QleILSTelbor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleINRMiborOis : public OvernightIndex {
      public:
        QleINRMiborOis(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleINRMifor : public IborIndex {
      public:
        QleINRMifor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleJPYEYTIBOR : public IborIndex {
      public:
        QleJPYEYTIBOR(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleKRWCd : public IborIndex {
      public:
        QleKRWCd(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleKRWKoribor : public IborIndex {
      public:
        QleKRWKoribor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleMXNTiie : public IborIndex {
      public:
        QleMXNTiie(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleMYRKlibor : public IborIndex {
      public:
        QleMYRKlibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleNOKNibor : public IborIndex {
      public:
        QleNOKNibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleNowa : public OvernightIndex {
      public:
        QleNowa(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleNZDBKBM : public IborIndex {
      public:
        QleNZDBKBM(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QlePHPPhiref : public IborIndex {
      public:
        QlePHPPhiref(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QlePLNPolonia : public OvernightIndex {
      public:
        QlePLNPolonia(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QlePrimeIndex : public OvernightIndex {
      public:
        QlePrimeIndex(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleRUBKeyRate : public IborIndex {
      public:
        QleRUBKeyRate(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleSAibor : public IborIndex {
      public:
        QleSAibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleSEKSior : public OvernightIndex {
      public:
        QleSEKSior(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleSEKStibor : public IborIndex {
      public:
        QleSEKStibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleSEKStina : public OvernightIndex {
      public:
        QleSEKStina(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleSGDSibor : public IborIndex {
      public:
        QleSGDSibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleSGDSor : public IborIndex {
      public:
        QleSGDSor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleSKKBribor : public IborIndex {
      public:
        QleSKKBribor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleSofrTerm : public IborIndex {
      public:
        QleSofrTerm(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleSoniaTerm : public IborIndex {
      public:
        QleSoniaTerm(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleSora : public OvernightIndex {
      public:
        QleSora(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleTHBBibor : public IborIndex {
      public:
        QleTHBBibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleTHBThor : public OvernightIndex {
      public:
        QleTHBThor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleTonarTerm : public IborIndex {
      public:
        QleTonarTerm(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

    class QleTWDTaibor : public IborIndex {
      public:
        QleTWDTaibor(
            const boost::shared_ptr<ObjectHandler::ValueObject>& properties,
            const QuantLib::Period& tenor,
            const QuantLib::Handle<QuantLib::YieldTermStructure>& h,
            bool permanent);
    };

}

#endif
