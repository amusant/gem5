/**
 * Copyright (c) 2018-2020 Inria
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
 * ARM autolock
 */

#ifndef __MEM_CACHE_REPLACEMENT_POLICIES_AUTOLOCK_HH__
#define __MEM_CACHE_REPLACEMENT_POLICIES_AUTOLOCK_HH__

#include "mem/cache/replacement_policies/base.hh"
#include "sim/system.hh"
#include <numeric>
namespace gem5 {
struct AutoLockL1Params;
struct AutoLockL2Params;
struct AutoLockBaseParams;
class BaseCache;
GEM5_DEPRECATED_NAMESPACE(ReplacementPolicy, replacement_policy);
namespace replacement_policy {

struct AutoLockL1Data;
struct AutoLockL2Data;

class AutoLockL2;
class AutoLockL1;

struct AutoLockData : public ReplacementData
{
  /** **/
  Base * basePolicy;
  std::shared_ptr<ReplacementData> base_policy_data;
  /** Tick on which the entry was last touched. */
  Addr addr;
  //when not valid it means that entries are still connected 
  //but not autorized to
  //be evicted (locked)
  bool valid=false;
  bool isZomby(){return !valid && addr!=-1;}
  bool isCleared(){return !valid && addr==-1;}
  virtual bool evictable(){return true;}
  /**
         * Default constructor. Invalidate data.
     */
  AutoLockData(Base * basePolicy) :  basePolicy(basePolicy),addr(-1),valid(false){
    base_policy_data=basePolicy->instantiateEntry();
  }
  virtual std::string debug_info(){
     return csprintf("");
  }
};
struct AutoLockL2Data : public AutoLockData
{
        std::vector<AutoLockL1Data*> peers;
        
        /**
         * Default constructor. Invalidate data.
         */
        bool evictable()override{return peers.empty();}
        AutoLockL2Data(Base * basePolicy) : AutoLockData(basePolicy),peers(){}
        std::string debug_info()override;
};
struct AutoLockL1Data : public AutoLockData
{
        AutoLockL2Data* l2peer;
        std::string l1name;
        /**
         * Default constructor. Invalidate data.
         */
        void zombify();
        void clear();
        
        AutoLockL1Data(Base * basePolicy,std::string _l1name) : 
        AutoLockData(basePolicy),l2peer(nullptr),l1name(_l1name)
        {
          
        }
};


class AutoLockBase : public Base{
  protected:
   Base * basePolicy;
   public:
    
    typedef AutoLockBaseParams Params;
    AutoLockBase(const Params &p);
    /*
      return if the Block can be find or has to be ignore and forgot
    */
    bool checkFind(const std::shared_ptr<ReplacementData>&replacement_data) const{
      AutoLockData* ptr=std::static_pointer_cast<AutoLockData>(
        replacement_data).get();
      return ptr->addr!=-1;
    };
       /**
     * Touch an entry to update its replacement data.
     * Sets its last touch tick as the current tick.
     *
     * @param replacement_data Replacement data to be touched.
     */
    virtual void touch(const std::shared_ptr<ReplacementData>& replacement_data , const PacketPtr pkt) override;
        void touch(const std::shared_ptr<ReplacementData>& replacement_data) const override {
      panic("SHOULD NOT BE USED\n");
    }
     /**
     * Invalidate replacement data to set it as the next probable victim.
     * Sets its last touch tick as the starting tick.
     *
     * @param replacement_data Replacement data to be invalidated.
     */
    virtual void invalidate(const std::shared_ptr<ReplacementData>& replacement_data) override;
        /*
     * Reset replacement data. Used when an entry is inserted.
     * Sets its last touch tick as the current tick.
     *
     * @param replacement_data Replacement data to be reset.
     */
    virtual void reset(const std::shared_ptr<ReplacementData>& replacement_data , const PacketPtr pkt) 
                                                                     override;
    void reset(const std::shared_ptr<ReplacementData>& replacement_data ) const
                                                                     override
    {
      panic("SHOULD NOT BE USED\n");
    }
    ReplaceableEntry* getBaseVictim(const ReplacementCandidates& candidates) const;
    ReplaceableEntry* getInvalidEntries(const ReplacementCandidates& candidates) const;
};

class AutoLockL2: public AutoLockBase
{
  protected:
    System* system;
    std::vector<AutoLockL1*> peers;
    std::map<Addr,AutoLockL2Data*> alive_entries;
    std::map<Addr,AutoLockL2Data*> zomby_entries;
    /** AUTOLOCK LRU-specific implementation of replacement data. */
  public:
    typedef AutoLockL2Params Params;
    AutoLockL2(const Params &p);
    ~AutoLockL2() = default;
    
    virtual void startup() override{
      //nothing to do ear
    }
    void register_l1(AutoLockL1* peer){
      peers.push_back(peer);
      //nothing to do ear
    }
    /**
     * Return true if reset succeeded (either not paired or successfully reset L2 state)
    */
    bool reset_peer(AutoLockL1Data* peer);
    /**
     * return true if sucessfully paired
    */
    bool pair_data(AutoLockL1Data* peer);

    void clear(AutoLockL2Data* ptr);
    void zombify(AutoLockL2Data* ptr);
    /**
     * Invalidate replacement data to set it as the next probable victim.
     * Sets its last touch tick as the starting tick.
     *
     * @param replacement_data Replacement data to be invalidated.
     */
    void invalidate(const std::shared_ptr<ReplacementData>& replacement_data)
                                                                    override;

    void reset(const std::shared_ptr<ReplacementData>& replacement_data , const PacketPtr pkt) 
                                                                     override;



    /**
     * Find replacement victim using LRU timestamps.
     *
     * @param candidates Replacement candidates, selected by indexing policy.
     * @return Replacement entry to be replaced.
     */
    ReplaceableEntry* getVictim(const ReplacementCandidates& candidates) const
                                                                     override;

    /**
     * Instantiate a replacement data entry.
     *
     * @return A shared pointer to the new replacement data.
     */
    std::shared_ptr<ReplacementData> instantiateEntry() override;
};

class AutoLockL1: public AutoLockBase
{
  protected:
  AutoLockL2* l2peer;//This is inited with parms
    /** AUTOLOCK LRU-specific implementation of replacement data. */
  public:
    typedef AutoLockL1Params Params;
    AutoLockL1(const Params &p);
    ~AutoLockL1() = default;
    //registering in l2 now
    virtual void startup() override{
      l2peer->register_l1(this);
    }
    /**
     * Invalidate replacement data to set it as the next probable victim.
     * Sets its last touch tick as the starting tick.
     *
     * @param replacement_data Replacement data to be invalidated.
     */
    void invalidate(const std::shared_ptr<ReplacementData>& replacement_data)
                                                                    override;

    /**
     * Reset replacement data. Used when an entry is inserted.
     * Sets its last touch tick as the current tick.
     *
     * We also search its pair in L2 and link it with it.
     * 
     * @param replacement_data Replacement data to be reset.
     * @param pkt Packet that generated this access.
     */
    void reset(const std::shared_ptr<ReplacementData>& replacement_data , const PacketPtr pkt) 
                                                                     override;
    /**
     * Find replacement victim using LRU timestamps.
     *
     * @param candidates Replacement candidates, selected by indexing policy.
     * @return Replacement entry to be replaced.
     */
    ReplaceableEntry* getVictim(const ReplacementCandidates& candidates) const
                                                                     override;

    /**
     * Instantiate a replacement data entry.
     *
     * @return A shared pointer to the new replacement data.
     */
    std::shared_ptr<ReplacementData> instantiateEntry() override;
};

} // namespace replacement_policy
} // namespace gem5

#endif