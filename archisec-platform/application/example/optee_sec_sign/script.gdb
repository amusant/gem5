#thread for victim and attack
set $victim=2
set $attack=1


define c_on
    monitor debug_flag:CacheStateView:on
end
define c_off
    monitor debug_flag:CacheStateView:off
end

define tlb_on
    monitor debug_flag:TLB:on
end
define tlb_off
    monitor debug_flag:TLB:off
end

define cache_skip_montmul
    b mbedtls_mpi_montmul
    commands
        c_off
        fin
        c_on
    end
end

define c_upd
    c_on
    si
    si
    c_off
end



