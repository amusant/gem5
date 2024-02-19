from m5.params import *
from m5.proxy import *
from m5.objects.ReplacementPolicies import BaseReplacementPolicy

class AutoLockBase(BaseReplacementPolicy):
    type = "AutoLockBase"
    cxx_class = "gem5::replacement_policy::AutoLockBase"
    cxx_header = "mem/cache/replacement_policies/autolock.hh"
    abstract=True
    policy= Param.BaseReplacementPolicy(NULL, "policy in which we are laid on top")
    
class AutoLockL2(AutoLockBase):
    type = "AutoLockL2"
    cxx_class = "gem5::replacement_policy::AutoLockL2"
    cxx_header = "mem/cache/replacement_policies/autolock.hh"
    system= Param.System(Parent.any,"system")
    

class AutoLockL1(AutoLockBase):
    type = "AutoLockL1"
    cxx_class = "gem5::replacement_policy::AutoLockL1"
    cxx_header = "mem/cache/replacement_policies/autolock.hh"
    l2_policy= Param.AutoLockL2(NULL,"Replacement policy")
    
    