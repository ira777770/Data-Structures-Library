#ifndef MYTEST_HPP
#define MYTEST_HPP

/* ************************************************************************** */

#include <string>

/* ************************************************************************** */
/* API                                                                         */
/* ************************************************************************** */

namespace mytest {

    enum class Structure : int {
        Vector = 1,
        List = 2,
        SetVec = 3,
        SetLst = 4,
        HeapVec = 5,
        PQHeap = 6
    };

    enum class DataType : int {
        Int = 1,
        Float = 2,
        Double = 3,
        String = 4
   
    };

    
    void mytest();

    
    void mytestVector();
    void mytestList();
    void mytestSetVec();
    void mytestSetLst();
    void mytestHeapVec();
    void mytestPQHeap();


} // namespace mytest

/* ************************************************************************** */

#endif // MYTEST_HPP