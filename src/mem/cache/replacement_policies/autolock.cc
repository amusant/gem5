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

#include "mem/cache/replacement_policies/autolock.hh"

#include <cassert>
#include <memory>
#include <algorithm>

#include "debug/AutoLock.hh"
#include "params/AutoLockL1.hh"
#include "params/AutoLockL2.hh"
#include "params/AutoLockBase.hh"
#include "sim/cur_tick.hh"
#include "mem/cache/base.hh"


namespace gem5
{

namespace replacement_policy
{

void AutoLockL1Data::zombify(){
    valid=false;
    //invalidating
    //base Policy
    basePolicy->invalidate(base_policy_data);
  
}
void AutoLockL1Data::clear(){
    valid=false;
    addr=-1;
    l2peer=nullptr;
    //invalidating
    basePolicy->invalidate(base_policy_data);
}
std::string AutoLockL2Data::debug_info(){
    std::vector<std::string> n_vec{};
    for(auto p: peers){
      if(std::find(n_vec.begin(),n_vec.end(),p->l1name)
      == n_vec.end()){
        n_vec.push_back(p->l1name);
      }
    }
    std::string al_src{""};
    for(auto s:n_vec){
        al_src+=(s+", ");
    }
      return csprintf("autolocked: %i, (%s)",!evictable(),al_src);
}
        

AutoLockBase:: AutoLockBase(const Params &p):Base(p){
    assert(p.policy);
    basePolicy=p.policy;
}

void AutoLockBase::touch(const std::shared_ptr<ReplacementData>& replacement_data , const PacketPtr pkt){
    AutoLockData* ptr=std::static_pointer_cast<AutoLockData>(
        replacement_data).get();
    basePolicy->touch(ptr->base_policy_data,pkt);
}
void AutoLockBase::invalidate(const std::shared_ptr<ReplacementData>& replacement_data){
    AutoLockData* ptr=std::static_pointer_cast<AutoLockData>(
        replacement_data).get();
    basePolicy->invalidate(ptr->base_policy_data);
}

void AutoLockBase::reset(const std::shared_ptr<ReplacementData>& replacement_data , const PacketPtr pkt){
    AutoLockData* ptr=std::static_pointer_cast<AutoLockData>(
        replacement_data).get();
    basePolicy->reset(ptr->base_policy_data,pkt);
}

//replacementData trickery
ReplaceableEntry* AutoLockBase::getBaseVictim(const ReplacementCandidates& candidates) const{
    std::map<ReplaceableEntry*, std::shared_ptr<ReplacementData>> restoremap;

    for (const auto& candidate : candidates) {
        AutoLockData* ptr=std::static_pointer_cast<AutoLockData>(candidate->replacementData).get();
        restoremap[candidate]=candidate->replacementData;
        //loading the defautl replacement Data
        candidate->replacementData=ptr->base_policy_data;
    }
    ReplaceableEntry* victim=basePolicy->getVictim(candidates);
    //reverting
    for (auto& item:restoremap) {
        item.first->replacementData=item.second;
    }
    return victim; 
}
ReplaceableEntry* AutoLockBase::getInvalidEntries(const ReplacementCandidates& candidates) const{
    for (const auto& candidate : candidates) {
        AutoLockData* ptr=std::static_pointer_cast<AutoLockData>(candidate->replacementData).get();
        if(ptr->isZomby() && ptr->evictable()){
            return candidate;
        }
    }
    for (const auto& candidate : candidates) {
        AutoLockData* ptr=std::static_pointer_cast<AutoLockData>(candidate->replacementData).get();
        if(!ptr->valid && ptr->evictable()){
            return candidate;
        }
    }
    return nullptr;
}



AutoLockL1::AutoLockL1(const Params &p)
  : AutoLockBase(p),l2peer(p.l2_policy)
{
    assert(l2peer);
}


void
AutoLockL1::invalidate(const std::shared_ptr<ReplacementData>& replacement_data)
{
    AutoLockL1Data* ptr=std::static_pointer_cast<AutoLockL1Data>(
        replacement_data).get();
    
    DPRINTF(AutoLock, "l1 repl_entry[%lx,%i] invalidated\n", 
    ptr->addr,ptr->isZomby());
    
    if(!l2peer->reset_peer(ptr)){
        panic("L2 peer not reset while invalidating l1 repl_entry[%lx,%i]", 
        ptr->addr,ptr->isZomby());
    }
    ptr->clear();
    AutoLockBase::invalidate(replacement_data);
}


void
AutoLockL1::reset(const std::shared_ptr<ReplacementData>& replacement_data, const PacketPtr pkt)
{
    AutoLockL1Data* ptr=std::static_pointer_cast<AutoLockL1Data>(
        replacement_data).get();
    AutoLockBase::reset(replacement_data,pkt);

    DPRINTF(AutoLock, "l1 repl_entry[%lx,%i] reset\n", 
    ptr->addr,ptr->isZomby());

    //reseting ancient peer
    if(!l2peer->reset_peer(ptr)){
        panic("L2 entry not found While reseting L1 DATA \n");
    }
    //trying to pair data with l2 entry
    ptr->addr=pkt->getAddr();
    ptr->valid=true;
    DPRINTF(AutoLock, "l1 repl_entry[%lx,%i] added\n",
    ptr->addr,ptr->isZomby());
    if(!l2peer->pair_data(ptr)){
        //pairing failed
        ptr->clear();
    }
    
}

ReplaceableEntry*
AutoLockL1::getVictim(const ReplacementCandidates& candidates) const
{
    ReplaceableEntry* temp=getInvalidEntries(candidates);
    if(temp){
        return temp;
    }
    return getBaseVictim(candidates);
}


//L2 AutoLock

AutoLockL2::AutoLockL2(const Params &p)
  : AutoLockBase(p),system(p.system),peers(0)
{
}    
bool AutoLockL2::reset_peer(AutoLockL1Data* peer){
    if(peer->addr==-1){
        //no entry paired
        return true;
    }
    if(!peer->l2peer){
        return false;
    }
    //
    auto l2entry=peer->l2peer;
    auto l1data=std::find(l2entry->peers.begin(),l2entry->peers.end(),peer);
    if(l1data==l2entry->peers.end())
        panic("l1 data not found among l1peer entries\n");
    l2entry->peers.erase(l1data);
        peer->clear();
        DPRINTF(AutoLock, "l2 repl_entry[%lx,%i] lost a l1 entry: peer[%i]\n",
                l2entry->addr,l2entry->isZomby(),l2entry->peers.size());
        if(!l2entry->valid && l2entry->peers.empty()){
                  clear(l2entry);
        }
    return true;
}
bool AutoLockL2::pair_data(AutoLockL1Data* peer){
    Addr addr=peer->addr&~(system->cacheLineSize()-1);
    auto l2entrypair=alive_entries.find(addr);
    
    if(l2entrypair==alive_entries.end()){
        return false;
        //panic("L2 entry not found While pairing L1 DATA \n");
    }
    auto l2entry=l2entrypair->second;
    
    l2entry->peers.push_back(peer);
    DPRINTF(AutoLock, "l2 repl_entry[%lx] gained a l1 entry: peer[%i]\n",l2entry->addr,l2entry->peers.size());
    //enforcing address conformiy (this maybe usefull if we deccide to transform addr at start)
    peer->addr=l2entry->addr;
    peer->l2peer=l2entry;
    return true;
}
void AutoLockL2::clear(AutoLockL2Data* ptr){
    
    panic_if(!ptr->peers.empty(),"Clearing a not empty entry WTF?");
    for(auto l1peer: ptr->peers){
        l1peer->clear();
    }
    ptr->valid=false;
    ptr->peers.clear();
    if(ptr->addr!=-1){
        DPRINTF(AutoLock, "l2 repl_entry[%lx,%i] cleared\n",
        ptr->addr,ptr->isZomby());
        zomby_entries.erase(ptr->addr);
        alive_entries.erase(ptr->addr);
        ptr->addr=-1;
    }
}
void AutoLockL2::zombify(AutoLockL2Data* ptr){
    for(auto l1peer: ptr->peers){
            l1peer->zombify();
    }
    ptr->valid=false;
    if(ptr->addr!=-1){
        DPRINTF(AutoLock, "l2 repl_entry[%lx,%i] zombified\n",
        ptr->addr,ptr->isZomby());
        alive_entries.erase(ptr->addr);
    }
    zomby_entries[ptr->addr]=ptr;
}
void AutoLockL2::invalidate(const std::shared_ptr<ReplacementData>& replacement_data){
     AutoLockL2Data* ptr=std::static_pointer_cast<AutoLockL2Data>(
        replacement_data).get();
    AutoLockBase::invalidate(replacement_data);
    ptr->valid=false;
    DPRINTF(AutoLock, "l2 repl_entry[%lx,%i] invalidated [remaining peers=%i]\n", 
    ptr->addr,ptr->isZomby(),ptr->peers.size());
    if(ptr->peers.empty()){
        clear(ptr);
    }else{
        zombify(ptr);
    }
}

void AutoLockL2::reset(const std::shared_ptr<ReplacementData>& replacement_data , const PacketPtr pkt){
    AutoLockL2Data* ptr=std::static_pointer_cast<AutoLockL2Data>(
        replacement_data).get();
    AutoLockBase::reset(replacement_data,pkt);
    clear(ptr);

    //creating entry
    Addr addr=pkt->getAddr()&~(system->cacheLineSize()-1);
    ptr->addr=addr;
    alive_entries[ptr->addr]=ptr;
    ptr->valid=true;
    DPRINTF(AutoLock, "l2 repl_entry[%lx,%i] created\n",
    ptr->addr,ptr->isZomby());
}

ReplaceableEntry* AutoLockL2::getVictim(const ReplacementCandidates& candidates) const
{
    assert(candidates.size() > 0);

    //if there are invalid entry we can directly chose them
    ReplaceableEntry* temp=getInvalidEntries(candidates);
    if(temp){
        return temp;
    }
    ReplacementCandidates filtered_candidates;


    for(auto& candidate: candidates){
            AutoLockL2Data* ptr=std::static_pointer_cast<AutoLockL2Data>(
        candidate->replacementData).get();
        if(ptr->evictable())
            filtered_candidates.push_back(candidate);
    }
    ReplaceableEntry* victim=getBaseVictim(filtered_candidates);
    //panic_if(!victim,"No Victim found! what happened?");
    if(!victim){
        victim=getBaseVictim(candidates);
    }

    panic_if(!victim,"No Victim found! what happened?");

    return victim;
}


std::shared_ptr<ReplacementData>
AutoLockL2::instantiateEntry()
{
    return std::shared_ptr<ReplacementData>(new AutoLockL2Data(basePolicy));
}

std::shared_ptr<ReplacementData>
AutoLockL1::instantiateEntry()
{
    std::string l1name{""};
    //only keeping the first letter and figure in SimObject
    for(auto c:name()){
        if(c=='.' || l1name.size()==0){
            l1name.push_back(c);
        }else if(l1name.back()=='.'){
             l1name.push_back(c);
        }else if(std::isdigit(c)){
          l1name.push_back(c);
        }
    }
    return std::shared_ptr<ReplacementData>(new AutoLockL1Data(basePolicy,l1name));
}



} // namespace replacement_policy
} // namespace gem5
