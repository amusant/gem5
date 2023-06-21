#include "dev/mmc/mmc.hh"
namespace gem5{


    MMC::MMC(Params &p):BasicPioDevice(p,0x260){
        
    }
    Tick MMC::read(PacketPtr pkt){
        assert(pkt->getAddr() >= pioAddr && pkt->getAddr() < pioAddr + pioSize);

        Addr daddr = pkt->getAddr() - pioAddr;
        DPRINTF(MMC, "(@%llx) read register %#x\n", pioAddr,daddr);
        Tick delay=read_SDHC(pkt);
        pkt->makeAtomicResponse();
       
        return delay;
    }

    Tick MMC::write(PacketPtr pkt){
        Addr daddr = pkt->getAddr() - pioAddr;
        assert(pkt->getAddr() >= pioAddr && pkt->getAddr() < pioAddr + pioSize);
        std::string data;
        Tick delay=write_SDHC(pkt);
        pkt->makeAtomicResponse();
        
        return delay;
    }

    Tick MMC::read_SDHC(PacketPtr pkt){

    }
    
    Tick MMC::write_SDHC(PacketPtr pkt);

}