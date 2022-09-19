source gdb/include.gdb

set $leak_on_probe_on=0

define cache_dump
    monitor dumpCache:0,l2
end

define callibrateCacheCheck
    monitor callibrateCacheCheck:0,l2
end

define calliCache
    tb *0x450000
    commands
        monitor callibrateCacheCheck:0,l2
        si
    end
end

define cache_check
    monitor cacheCheck:0,l2
end



define test_leak_start_wnd
    b bignum.c:2253
    commands
        monitor dumpCache:0,l2
        c
    end
end

define test_leak_end_wnd
    b bignum.c:2271
    commands
        monitor dumpCache:0,l2
        c
    end
end

define test_leak_montmul
    b bignum.c:2033
    commands
        monitor dumpCache:0,l2
        c
    end
end

define test_leak_on_attack
    if $leak_on_probe_on == 0
        #breakpoint at the start of PpTask_probe
        tb *0x450000
        commands
            cache_check
            cont
        end
    end
    c
end

define leak_on_probe
    set $leak_on_probe_on=1
    tb *0x450000
    commands
        cache_check
        leak_on_probe
        cont
    end
end


#breaking on window entry (state=2)
define entry_leak
    tb bignum.c:2253
    commands
        echo start window=>
        p nblimbs
        exit_leak
        test_leak_on_attack
    end
end

#breaking on window exit (state=1)
define exit_leak
    tb bignum.c:2271
    commands
        entry_leak
        echo end window=>
        p nblimbs
        echo wbits=
        p wbits
        test_leak_on_attack
    end
end

define montmul_leak
    b bignum.c:2033
    commands
        echo montmul => 
        test_leak_on_attack
    end
end

define auto_leak
    set pagination off
    symbol-file 
    add-symbol-file ../../lib/optee_tf-a//optee_os/out/arm/core/tee.elf
    tb rsa_exptmod.c:101
    commands
        setup_leaks 
    end
end


define set_leak_log #$arg0
    shell rm $arg0
    set logging file $arg0
    set logging overwrite
    set logging on 
    show logging
end

define setup_leaks 
    set_leak_log gdb_leak.log
    shell date
    montmul_leak
    entry_leak
    #exit_leak
    leak_on_probe
    bignum_progession
end