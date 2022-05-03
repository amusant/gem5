#thread for victim and attack
set $victim=3
set $attack=2


define set_log
    shell rm gdb.log
    set logging file gdb.log
    set logging on 
    show logging
end

define print_curr_i
    thread $attack
    echo i=>
    p $x26
    thread $victim
end


define print_next_i_f
    #breakpoint at the start of PpTask_probe
    tb *0x448000
    commands
        print_curr_i
        cont
    end
    thread $attack
    cont
end

define print_next_i
    print_next_i_f
end



#breaking on window entry (state=2)
define temp_bn_break
    tb bignum.c:2253
    commands
        echo start window=>
        p nblimbs
        temp_end_bn_break
        print_next_i 
    end
end

#breaking on window exit (state=1)
define temp_end_bn_break
    tb bignum.c:2271
    commands
        temp_bn_break
        echo end window=>
        p nblimbs
        echo wbits=
        p wbits
        print_next_i 
    end
end

#breaking on nblimbs update
define nblimbs_break
    b bignum.c:2226
    commands
        p nblimbs
        print_next_i
    end
end

#displaying nblimbs evolution
define bignum_progession
    b bignum.c:2226
    commands
        echo nblimbs_upd => 
        p nblimbs
        c
    end
end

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

define break_montmul
    b bignum.c:2033
    commands
    echo montmul => 
    print_next_i
    end
end


define setup_sym
    symbol-file 
    add-symbol-file ../../lib/optee_tf-a//optee_os/out/arm/core/tee.elf
    thread $victim
    b rsa_exptmod.c:101
end

define auto
    set pagination off
    symbol-file 
    add-symbol-file ../../lib/optee_tf-a//optee_os/out/arm/core/tee.elf
    thread $victim
    tb rsa_exptmod.c:101
    commands
        setup_bn
    end
end

define setup_bn
    set_log
    shell date
    break_montmul
    temp_bn_break
    bignum_progession
    tb bignum.c:2213
    commands
        echo start loop :\n
        print_next_i
    end
    tb bignum.c:2093
    commands
        echo start mbedtls_mpi_exp_mod :\n 
        print_next_i
    end
    tb bignum.c:2224
    commands
        echo end loop :\n
        print_next_i
    end
    tb bignum.c:2313
    commands
        echo end exp_mod :\n
        print_next_i
    end
    thread $victim
end

define cache_dump
    monitor dumpCache:0,l2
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

define test_leaks 
    set_log
    shell date
    #break montmul
    b bignum.c:2033
    commands
        echo "montmul"
    end
    bignum_progession
end