/*
 * Copyright (c) 2012-2014,2017 ARM Limited
 * All rights reserved.
 *
 * The license below extends only to copyright in the software and shall
 * not be construed as granting a license to any other intellectual
 * property including but not limited to intellectual property relating
 * to a hardware implementation of the functionality of the software
 * licensed hereunder.  You may use the software subject to the license
 * terms below provided that you ensure that this notice is replicated
 * unmodified and in its entirety in all distributions of the software,
 * modified or unmodified, in source code or in binary form.
 *
 * Copyright (c) 2003-2005,2014 The Regents of The University of Michigan
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met: redistributions of source code must retain the above copyright
 * notice, this list of conditions and the following disclaimer;
 * redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution;
 * neither the name of the copyright holders nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/**
 * @file
 * Declaration of a base set associative tag store.
 */

#ifndef __MEM_CACHE_TAGS_TAG_TRACKER_HH__
#define __MEM_CACHE_TAGS_TAG_TRACKER_HH__

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "base/logging.hh"
#include "base/types.hh"
#include "mem/cache/base.hh"
#include "mem/cache/cache_blk.hh"
#include "mem/cache/replacement_policies/autolock.hh"
#include "mem/cache/replacement_policies/replaceable_entry.hh"
#include "mem/cache/tags/base.hh"
#include "mem/cache/tags/indexing_policies/base.hh"
#include "mem/packet.hh"
#include "params/TagTracker.hh"

namespace gem5
{

/**
 * Autolock support Tool for tags
 */
class TagTracker : public BaseTags
{
  protected:
    BaseTags* integratedTags;

    /**/
    //Tracking enable switch
    bool tracking=false;
    struct TrackingEntry{
        enum EntryState_E{
            IN, OUT, ACCESS
        };
        Tick tick;
        uint32_t set;
        uint32_t way;
        bool secure;
        Addr pa;
        std::string pk_info;
        EntryState_E state;//if false it implies that this entry is leaving cache
    };
    std::vector<TrackingEntry> track_buffer;


  public:
    /** Convenience typedef. */
     typedef TagTrackerParams Params;
    //
    /**
     * Construct and initialize this tag store.
     */
    TagTracker(const Params &p):
    BaseTags(p),
    integratedTags(p.tags)
    {
        assert(integratedTags);
    };

    /**
     * Destructor
     */
    virtual ~TagTracker() {};
    public:
    void startTracking(){
        if(tracking){
            warn("Tracking is already ON. You are probably not finishing tracking correctly");
        }
        track_buffer.clear();
        tracking=true;
    }

    virtual std::string printBlk(CacheBlk &blk)const override
    {
        return integratedTags->printBlk(blk);
    }
    std::string finishTracking(){
        std::map<TrackingEntry::EntryState_E,std::string> entry_st_str={
            {TrackingEntry::IN,"IN"},
            {TrackingEntry::OUT,"OUT"},
            {TrackingEntry::ACCESS,"ACC"}
        };
        std::string out="";
        if(tracking){
            for(auto e:track_buffer){
                out+=csprintf("%i:%s way:0x%x set:0x%x secure:%i pa:0x%llx info:%s\n",
                e.tick,
                entry_st_str[e.state].c_str(),e.way,e.set,e.secure,
                e.pa,e.pk_info);
            };
            tracking=false;
            track_buffer.clear();
        }
        return out;
    }


    /**
     * Initialize blocks as CacheBlk instances.
     */
    void tagsInit() override{
        integratedTags->tagsInit();
    };

    /**
     * This function updates the tags when a block is invalidated. It also
     * updates the replacement data.
     *
     * @param blk The block to invalidate.
     */
    void invalidate(CacheBlk *blk) override {
        if(tracking && blk->isValid()){
            TrackingEntry te={
                .tick=curTick(),
                .set=blk->getSet(),
                .way=blk->getWay(),
                .secure=blk->isSecure(),
                .pa=regenerateBlkAddr(blk),
                .pk_info=blk->_mmu_translation_info,
                .state=TrackingEntry::OUT};
                track_buffer.push_back(te);
        }
        integratedTags->invalidate(blk);
    };

    /**
     * Access block and update replacement data. May not succeed, in which case
     * nullptr is returned. This has all the implications of a cache access and
     * should only be used as such. Returns the tag lookup latency as a side
     * effect.
     *
     * @param pkt The packet holding the address to find.
     * @param lat The latency of the tag lookup.
     * @return Pointer to the cache block if found.
     */
    CacheBlk* accessBlock(const PacketPtr pkt, Cycles &lat) override
    {
        CacheBlk* blk=integratedTags->accessBlock(pkt,lat);
        //tracking ACCESS HERE
        if(tracking && blk!=nullptr && blk->isValid()){
            TrackingEntry te={
            .tick=curTick(),
            .set=blk->getSet(),
            .way=blk->getWay(),
            .secure=pkt->isSecure(),
            .pa=pkt->getAddr(),
            .pk_info=pkt->req->_mmu_translation_info,
            .state=TrackingEntry::ACCESS};
            track_buffer.push_back(te);
        }
        return blk;
    }
    /**
     * Finds the block in the cache without touching it.
     *
     * @param addr The address to look for.
     * @param is_secure True if the target memory space is secure.
     * @return Pointer to the cache block.
     */
    CacheBlk *findBlock(Addr addr, bool is_secure) const override{
        return integratedTags->findBlock(addr,is_secure);
    };
    /**
     * Find replacement victim based on address. The list of evicted blocks
     * only contains the victim.
     *
     * @param addr Address to find a victim for.
     * @param is_secure True if the target memory space is secure.
     * @param size Size, in bits, of new block to allocate.
     * @param evict_blks Cache blocks to be evicted.
     * @return Cache block to be replaced.
     */
    CacheBlk* findVictim(Addr addr, const bool is_secure,
                         const std::size_t size,
                         std::vector<CacheBlk*>& evict_blks) override
    {
        return integratedTags->findVictim(addr,is_secure,size,evict_blks);
    }

    /**
     * Insert the new block into the cache and update replacement data.
     *
     * @param pkt Packet holding the address to update
     * @param blk The block to update.
     */
    void insertBlock(const PacketPtr pkt, CacheBlk *blk) override
    {
        //tracking INSERT HERE
        if(tracking){
            TrackingEntry te={
            .tick=curTick(),
            .set=blk->getSet(),
            .way=blk->getWay(),
            .secure=pkt->isSecure(),
            .pa=pkt->getAddr(),
            .pk_info=pkt->req->_mmu_translation_info,
            .state=TrackingEntry::IN};
            track_buffer.push_back(te);
        }

        // Insert block
        integratedTags->insertBlock(pkt,blk);
    }

    void moveBlock(CacheBlk *src_blk, CacheBlk *dest_blk) override
    {
        /**/
        //auto dest_it=std::find(pending_blk.begin(),pending_blk.end(),dest_blk);
        //if(dest_it!=pending_blk.end())
        //    pending_blk.erase(dest_it);
        integratedTags->moveBlock(src_blk,dest_blk);
    }

    /**
     * Limit the allocation for the cache ways.
     * @param ways The maximum number of ways available for replacement.
     */
    virtual void setWayAllocationMax(int ways) override
    {
        integratedTags->setWayAllocationMax(ways);
    }

    /**
     * Get the way allocation mask limit.
     * @return The maximum number of ways available for replacement.
     */
    virtual int getWayAllocationMax() const override
    {
        return integratedTags->getWayAllocationMax() ;
    }

    /**
     * Regenerate the block address from the tag and indexing location.
     *
     * @param block The block.
     * @return the block address.
     */
    Addr regenerateBlkAddr(const CacheBlk* blk) const override
    {
        return integratedTags->regenerateBlkAddr(blk);
    }

    void forEachBlk(std::function<void(CacheBlk &)> visitor) override 
    {
        integratedTags->forEachBlk(visitor);
    }

    void forEachBlk(std::function<void(CacheBlk &)> visitor,bool only_evictable)  override 
    {
        integratedTags->forEachBlk(visitor,only_evictable);
    }


    bool anyBlk(std::function<bool(CacheBlk &)> visitor) override {
        return integratedTags->anyBlk(visitor);
    }
};

} // namespace gem5

#endif //__MEM_CACHE_TAGS_TAG_TRACKER_HH__
