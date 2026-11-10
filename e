==18823== Memcheck, a memory error detector
==18823== Copyright (C) 2002-2026, and GNU GPL'd, by Julian Seward et al.
==18823== Using Valgrind-3.27.1 and LibVEX; rerun with -h for copyright info
==18823== Command: ./ft_vox
==18823== 
==18823== 
==18823== Process terminating with default action of signal 2 (SIGINT)
==18823==    at 0x50935ED: syscall (in /nix/store/pqyiidz5mi73wv5f91d48s9plcqyj5bz-glibc-2.44-57/lib/libc.so.6)
==18823==    by 0x5A42A56: g_cond_wait (in /nix/store/ddqbzpn77xmi900rj1a7wy8b5lbwm4ay-glib-2.88.3/lib/libglib-2.0.so.0.8800.3)
==18823==    by 0x59CE45B: g_async_queue_pop_intern_unlocked (in /nix/store/ddqbzpn77xmi900rj1a7wy8b5lbwm4ay-glib-2.88.3/lib/libglib-2.0.so.0.8800.3)
==18823==    by 0x5A43513: g_thread_pool_spawn_thread (in /nix/store/ddqbzpn77xmi900rj1a7wy8b5lbwm4ay-glib-2.88.3/lib/libglib-2.0.so.0.8800.3)
==18823==    by 0x5A4320D: g_thread_proxy (in /nix/store/ddqbzpn77xmi900rj1a7wy8b5lbwm4ay-glib-2.88.3/lib/libglib-2.0.so.0.8800.3)
==18823==    by 0x5009750: start_thread (in /nix/store/pqyiidz5mi73wv5f91d48s9plcqyj5bz-glibc-2.44-57/lib/libc.so.6)
==18823==    by 0x5095813: clone (in /nix/store/pqyiidz5mi73wv5f91d48s9plcqyj5bz-glibc-2.44-57/lib/libc.so.6)
==18823== 
==18823== HEAP SUMMARY:
==18823==     in use at exit: 1,325,794 bytes in 20,957 blocks
==18823==   total heap usage: 33,148 allocs, 12,191 frees, 4,837,523 bytes allocated
==18823== 
==18823== LEAK SUMMARY:
==18823==    definitely lost: 548 bytes in 3 blocks
==18823==    indirectly lost: 39 bytes in 2 blocks
==18823==      possibly lost: 41,139 bytes in 1,060 blocks
==18823==    still reachable: 1,262,052 bytes in 19,667 blocks
==18823==         suppressed: 0 bytes in 0 blocks
==18823== Rerun with --leak-check=full to see details of leaked memory
==18823== 
==18823== For lists of detected and suppressed errors, rerun with: -s
==18823== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
