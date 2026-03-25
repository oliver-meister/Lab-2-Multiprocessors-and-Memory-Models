#include "user_locks.hpp"
#include <emmintrin.h>

user_lock_dekker::user_lock_dekker()
    : user_lock() {
    m_flag[0].val.store(false, std::memory_order_relaxed);
    m_flag[1].val.store(false, std::memory_order_relaxed);
    m_turn.store(0, std::memory_order_relaxed);
}

void user_lock_dekker::lock(int thread_id) {

    m_flag[thread_id].val.store(true, std::memory_order_seq_cst); // Thread 1 sets flag1 = True, Next Tread 2 sets flag2= True  ---> Both ops are stored and stuck in write buffers
    while(m_flag[1 - thread_id].val.load(std::memory_order_seq_cst) == true){ // Tread 1 reads flag2, new value of flag2 is still in tread2's write buffer hence thread 1 reads false
        if (m_turn.load(std::memory_order_relaxed) != thread_id){
            m_flag[thread_id].val.store(false, std::memory_order_relaxed);
            // we wait for the flag
            while(m_turn.load(std::memory_order_relaxed) != thread_id) {
                _mm_pause();
            }
            m_flag[thread_id].val.store(true, std::memory_order_seq_cst);
        }
        else {
            _mm_pause();
        }                                                 
    }

}

void user_lock_dekker::unlock(int thread_id) {
    // TODO: Implement the lock release part of the Dekker algorithm here
    // m_turn.store(1 - thread_id);
    m_turn.store(1 - thread_id, std::memory_order_relaxed);
    m_flag[thread_id].val.store(false, std::memory_order_release);
}
