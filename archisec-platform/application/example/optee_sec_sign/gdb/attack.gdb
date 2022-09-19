source include.gdb

define set_log
    set logging off 
    shell rm attack_gdb.log
    set logging file attack_gdb.log
    set logging on 
    show logging
end



define print_curr_i
    #thread $attack
    echo i=>
    p $x27
    #thread $victim
end

define print_next_i_f
    #breakpoint at the start of PpTask_probe
    tb *0x450000
    commands
        print_curr_i
        cont
    end
    #thread $attack
    cont
end

define print_next_i
    print_next_i_f
end


#breaking on window entry (state=2)
define attack_wnd_entry
    tb bignum.c:2253
    commands
        echo start window=>
        p nblimbs
        attack_wnd_exit
        print_next_i 
    end
end

#breaking on window exit (state=1)
define attack_wnd_exit
    tb bignum.c:2271
    commands
        attack_wnd_entry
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


define attack_montmul
    b bignum.c:2033
    commands
    echo montmul => 
    print_next_i
    end
end


define setup_sym
    symbol-file 
    add-symbol-file ../../../../lib/optee_tf-a//optee_os/out/arm/core/tee.elf
    #thread $victim
    b rsa_exptmod.c:101
end

define auto
    set pagination off
    symbol-file 
    add-symbol-file ../../../../lib/optee_tf-a//optee_os/out/arm/core/tee.elf
    #thread $victim
    tb rsa_exptmod.c:101
    commands
        setup_bn
        echo "auto attack process"
    end
end

define setup_bn
    set_log
    shell date
    attack_montmul
    attack_wnd_entry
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
    #thread $victim
end