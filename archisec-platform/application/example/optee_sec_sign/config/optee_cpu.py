import os
import m5
from m5.util import addToPath
from m5.objects import *
from m5.options import *
import argparse
import sys
m5.util.addToPath('../..')

from common import SysPaths
from common import MemConfig
from common import ObjectList
from common.cores.arm import HPI
from m5.util.fdthelper import *
from optee_misc import *

# Pre-defined CPU configurations. Each tuple must be ordered as : (cpu_class,
# l1_icache_class, l1_dcache_class, walk_cache_class, l2_Cache_class). Any of
# the cache class may be 'None' if the particular cache is not present.
HPI_WalkCacheI=HPI.HPI_WalkCache if hasattr(HPI, 'HPI_WalkCache') else None
HPI_WalkCacheD=HPI.HPI_WalkCache if hasattr(HPI, 'HPI_WalkCache') else None
cpu_types = {
    "atomic" : ( AtomicSimpleCPU, AtomicSimpleCPU, None, None, None,None, None),
    "minor" : (MinorCPU,AtomicSimpleCPU,
               L1I, L1D,
               WalkCache,WalkCache,
               L2),
    "timing" : (TimingSimpleCPU,AtomicSimpleCPU,
               HPI.HPI_ICache, HPI.HPI_DCache,
              HPI_WalkCacheI,HPI_WalkCacheD,
              HPI.HPI_L2),
    "hpi" : ( HPI.HPI,AtomicSimpleCPU,
              HPI.HPI_ICache, HPI.HPI_DCache,
              HPI_WalkCacheI,HPI_WalkCacheD,
              HPI.HPI_L2),
    "O3" : ( DerivO3CPU,AtomicSimpleCPU,
              HPI.HPI_ICache, HPI.HPI_DCache,
              HPI_WalkCacheI,HPI_WalkCacheD,
              HPI.HPI_L2)
}

