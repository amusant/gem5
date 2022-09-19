#displaying nblimbs evolution
define bignum_progession
    b bignum.c:2226
    commands
        echo nblimbs_upd => 
        p nblimbs
        c
    end
end

define connect
    eval "target remote localhost:%u",$gdb_port
end

#table for key breakpoint
define break_start_wnd
    b bignum.c:2253
end

define break_end_wnd
    b bignum.c:2271
end

define break_montmul
    b bignum.c:2033
end

define break_cache_probe
    b *0x450000
end