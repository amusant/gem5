

#include "mem/port.hh"
#include "pyproto/pydevices/py_pio.hh"
#include "params/PyMemProtect.hh"

namespace gem5
{
    


class PyMemProtect:public PyPioDevice {

    
    /** Parameters of communication monitor */
    PARAMS(PyMemProtect);

    /**
     * Constructor based on the Python params
     *
     * @param params Python parameters
     */
    PyMemProtect(const Params &params);

    void init() override;
    void startup() override;
    public: // SimObject interfaces
    Port &getPort(const std::string &if_name,
                  PortID idx=InvalidPortID) override;
    
    class PyMemProtectRequestPort : public RequestPort
    {

      public:

        PyMemProtectRequestPort(const std::string& _name, PyMemProtect& _mpu)
            : RequestPort(_name, &_mon), mpu(_mpu)
        { }

      protected:

        void recvFunctionalSnoop(PacketPtr pkt)
        {
            mpu.mpu_recvFunctionalSnoop(pkt);
        }

        Tick recvAtomicSnoop(PacketPtr pkt)
        {
            return mpu.mpu_recvAtomicSnoop(pkt);
        }

        bool recvTimingResp(PacketPtr pkt)
        {
            return mpu.mpu_recvTimingResp(pkt);
        }

        void recvTimingSnoopReq(PacketPtr pkt)
        {
            mpu.mpu_recvTimingSnoopReq(pkt);
        }

        void recvRangeChange()
        {
            mpu.mpu_recvRangeChange();
        }

        bool isSnooping() const
        {
            return mpu.mpu_isSnooping();
        }

        void recvReqRetry()
        {
            mpu.mpu_recvReqRetry();
        }

        void recvRetrySnoopResp()
        {
            mpu.mpu_recvRetrySnoopResp();
        }

      private:

        PyMemProtect& mpu;

    };
    
    class PyMemProtectResponsePort : public ResponsePort
    {

      public:

        PyMemProtectResponsePort(const std::string& _name, PyMemProtect& _mpu)
            : ResponsePort(_name, &_mon), mpu(_mpu)
        { }

      protected:

        void recvFunctional(PacketPtr pkt)
        {
            mpu.mpu_recvFunctional(pkt);
        }

        Tick recvAtomic(PacketPtr pkt)
        {
            return mpu.mpu_recvAtomic(pkt);
        }

        bool recvTimingReq(PacketPtr pkt)
        {
            return mpu.mpu_recvTimingReq(pkt);
        }

        bool recvTimingSnoopResp(PacketPtr pkt)
        {
            return mpu.mpu_recvTimingSnoopResp(pkt);
        }

        AddrRangeList getAddrRanges() const
        {
            return mpu.mpu_getAddrRanges();
        }

        void recvRespRetry()
        {
            mpu.mpu_recvRespRetry();
        }

        bool tryTiming(PacketPtr pkt)
        {
            return mpu.mpu_tryTiming(pkt);
        }

      private:

        PyMemProtect& mpu;

    };

    PyMemProtectPort memSidePort;
    PyMemProtectPort cpuSidePort;
    
    void mpu_recvFunctional(PacketPtr pkt);

    void mpu_recvFunctionalSnoop(PacketPtr pkt);

    Tick mpu_recvAtomic(PacketPtr pkt);

    Tick mpu_recvAtomicSnoop(PacketPtr pkt);

    bool mpu_recvTimingReq(PacketPtr pkt);

    bool mpu_recvTimingResp(PacketPtr pkt);

    void mpu_recvTimingSnoopReq(PacketPtr pkt);

    bool mpu_recvTimingSnoopResp(PacketPtr pkt);

    void mpu_recvRetrySnoopResp();

    AddrRangeList mpu_getAddrRanges() const;

    bool mpu_isSnooping() const;

    void mpu_recvReqRetry();

    void mpu_recvRespRetry();

    void mpu_recvRangeChange();

    bool mpu_tryTiming(PacketPtr pkt);
};

} // namespace gem5