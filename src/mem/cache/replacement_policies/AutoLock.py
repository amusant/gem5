from m5.params import *
from m5.proxy import *
from m5.objects.ReplacementPolicies import BaseReplacementPolicy

class AutoLockL2(BaseReplacementPolicy):
    type = "AutoLockL2"
    cxx_class = "gem5::replacement_policy::AutoLockL2"
    cxx_header = "mem/cache/replacement_policies/autolock.hh"
    system= Param.System(Parent.any,"system")

class AutoLockL1(BaseReplacementPolicy):
    type = "AutoLockL1"
    cxx_class = "gem5::replacement_policy::AutoLockL1"
    cxx_header = "mem/cache/replacement_policies/autolock.hh"
    l2_policy=Param.AutoLockL2(NULL,"Replacement policy")
    
    