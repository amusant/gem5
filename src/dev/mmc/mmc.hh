
#pragma once

#include "dev/dma_device.hh"
#include "dev/io_device.hh"
#include "mem/packet.hh"
#include "mem/packet_access.hh"
#include "params/MMC.h"


namespace gem5
{
class MMC : public BasicPioDevice
{
  public:
    std::vector<uint8_t> reg;
  PARAMS(MMC);
  public:
    
    MMC(Params &p);
    virtual Tick read(PacketPtr pkt);
    virtual Tick write(PacketPtr pkt);
    enum SDHC_reg_t{
        MMC_SADDR = 0x0000, //System address/ Argument 2 register , default: 0x00000000
        MMC_BLKSIZ = 0x0004, //Block size register , default: 0x0000
        MMC_BLKCNT = 0x0006, //Block count register , default: 0x0000
        MMC_ARG = 0x0008, //Argument register , default: 0x00000000
        MMC_TRANSMOD = 0x000c, //Transfer mode register , default: 0x0000
        MMC_CMD = 0x000e, //Command register , default: 0x0000
        MMC_RESP0 = 0x0010, //Response register bit [31:0] , default: 0x00000000
        MMC_RESP1 = 0x0014, //Response register bit [63:32] , default: 0x00000000
        MMC_RESP2 = 0x0018, //Response register bit [95:64] , default: 0x00000000
        MMC_RESP3 = 0x001c, //Response register bit [127:98] , default: 0x00000000
        MMC_BUFFER = 0x0020, //Buffer data port register , default: 0x00000000
        MMC_PRESTS = 0x0024, //Present state register , default: 0x1fff0000
        MMC_HOSTCTRL1 = 0x0028, //Host control 1 register , default: 0x00
        MMC_PWRCTRL = 0x0029, //Power control register , default: 0x00
        MMC_BLKGAPCTRL = 0x002a, //Block gap control register , default: 0x00
        MMC_CLKCTRL = 0x002c, //Clock control Register , default: 0x0000
        MMC_TIMEOUT = 0x002e, //Timeout control register , default: 0x00
        MMC_SWRST = 0x002f, //Software reset register , default: 0x00
        MMC_NORINTSTS = 0x0030, //Normal interrupt status register , default: 0x0000

        MMC_ERRINTSTS = 0x0032, //Error interrupt status register , default: 0x0000
        MMC_NORINTSTSENA = 0x0034, //Normal interrupt status enable register , default: 0x0000
        MMC_ERRINTSTSENA = 0x0036, //Error interrupt status enable register , default: 0x0000
        MMC_NORINTSIGENA = 0x0038, //Normal interrupt signal enable register , default: 0x0000
        MMC_ERRINTSIGENA = 0x003a, //Error interrupt signal enable register , default: 0x0000
        MMC_ACMDERRSTS = 0x003c, //Auto CMD error status register , default: 0x0000
        MMC_HOSTCTRL2 = 0x003e, //Host Control 2 Register , default: 0x0000
        MMC_CAP = 0x0040, //44ed0000 Capabilities register , default: 0x80002007
        MMC_FEACMD = 0x0050, //Force event register for Auto CMD error status , default: 0x0000
        MMC_FEERRINT = 0x0052, //Force event register for error interrupt status , default: 0x0000
        MMC_ADMAERRSTS = 0x0054, //ADMA error status register , default: 0x0000
        MMC_ADMAADDR = 0x0058, //00000000 ADMA system address register , default: 0x00000000
        MMC_PVALINIT = 0x0060, //Preset value register for Initialization , default: 0x0000
        MMC_PVALDS = 0x0062, //Preset value register for Default Speed , default: 0x0000
        MMC_PVALHS = 0x0064, //Preset value register for High Speed , default: 0x0000
        MMC_PVALSDR12 = 0x0066, //Preset value register for SDR12 , default: 0x0000
        MMC_PVALSDR25 = 0x0068, //Preset value register for SDR25 , default: 0x0000
        MMC_PVALSDR50 = 0x006a, //Preset value register for SDR50 , default: 0x0000
        MMC_PVALSDR104 = 0x006c, //Preset value register for SDR104 , default: 0x0000
        MMC_PVALDDR50 = 0x006e, //Preset value register for DDR50 , default: 0x0000
        MMC_BOOTTIMEOUT = 0x0070, //Boot timeout control register , default: 0x00000000
        MMC_PVALHS400 = 0x0074, //Preset value register for HS400 , default: 0x0000
        MMC_VENDOR = 0x0078, //Vendor register , default: 0x0000
        MMC_SLOTINTSTS = 0x00fc, //Slot interrupt status register , default: 0x0000
        MMC_VERSION = 0x00fe, //Host controller version register , default: 0x1002
        MMC_CQVER = 0x0200, //Command queueing version register , default: 0x00000510
        MMC_CQCAP = 0x0204, //Command queueing capabilities register , default: 0x00000000
        MMC_CQCFG = 0x0208, //Command queueing configuration register , default: 0x00000000
        MMC_CQCTRL = 0x020c, //Command queueing control register , default: 0x00000000
        MMC_CQINTSTS = 0x0210, //Command queueing interrupt status register , default: 0x00000000
        MMC_CQINTSTSENA = 0x0214, //Command queueing interrupt status enable register , default: 0x00000000
        MMC_CQINTSIGENA = 0x0218, //Command queueing interrupt signal enable register  , default: 0x00000000

        MMC_CQINTCOAL = 0x021c, //Command queueing interrupt coalescing register , default: 0x00000000
        MMC_CQTDLBA = 0x0220, //Command queueing task descriptor list base address register , default: 0x00000000
        MMC_CQTDLBAU = 0x0224, //Command queueing task descriptor list base address upper 32bits register , default: 0x00000000
        MMC_CQTDB = 0x0228, //Command queueing task doorbell register , default: 0x00000000
        MMC_CQTDBN = 0x022c, //Command queueing task doorbell notification register , default: 0x00000000
        MMC_CQDQSTS = 0x0230, //Command queueing device queue status register , default: 0x00000000
        MMC_CQDPT = 0x0234, //Command queueing device pending tasks register , default: 0x00000000
        MMC_CQTCLR = 0x0238, //Command queueing task clear register , default: 0x00000000
        MMC_CQSSC1 = 0x0240, //Command queueing send status configuration register 1 , default: 0x00011000
        MMC_CQSSC2 = 0x0244, //Command queueing send status configuration register 2 , default: 0x00000000
        MMC_CQCRDT = 0x0248, //Command queueing command response for direct-command task register , default: 0x00000000
        MMC_CQRMEM = 0x0250, //Command queueing response mode error mask register , default: 0xfdf9a080
        MMC_CQTEI = 0x0254, //Command queueing task error information register , default: 0x00000000
        MMC_CQCRI = 0x0258, //Command queueing command response index register , default: 0x00000000
        MMC_CQCRA = 0x025c //Command queueing command response argument register , default: 0x00000000
    };
    Tick read_SDHC(PacketPtr pkt);
    
    Tick write_SDHC(PacketPtr pkt);
};
}