#include "traversable.hpp"
namespace lasd {

    /* ***************************************************************************/

    //----------------- TRAVERSABLE -----------------------
    template<typename Data>
    template<typename Accumulator>
    inline Accumulator TraversableContainer<Data>::Fold(FoldFun<Accumulator> fun, Accumulator acc) const {
        Traverse(
            [fun, &acc](const Data& dat) {
                acc = fun(dat, acc);
            }
        );

        return acc;
    }



    template <typename Data>
    inline bool TraversableContainer<Data>::Exists(const Data& val) const noexcept {
        bool exist = false;

        Traverse(
            [&val, &exist](const Data& dat) {
                exist |= (dat == val);
            }
        );

        return exist;
    }

    //----------------- PRE ORDER -----------------------

    template <typename Data>
    inline void PreOrderTraversableContainer<Data>::Traverse(TraverseFun fun) const {
        PreOrderTraverse(fun);
    }

    template <typename Data>
    template <typename Accumulator>
    inline Accumulator PreOrderTraversableContainer<Data>::PreOrderFold(
        FoldFun<Accumulator> fun,
        Accumulator acc) const {

        PreOrderTraverse(
            [fun, &acc](const Data& dat) {
                acc = fun(dat, acc);
            }
        );

        return acc;
    }

    //----------------- POST ORDER -----------------------
    template<typename Data>
    inline void PostOrderTraversableContainer<Data>::Traverse(TraverseFun fun) const
    {
        PostOrderTraverse(fun);
    }
    template<typename Data>
    template<typename Accumulator>
    inline Accumulator PostOrderTraversableContainer<Data>::PostOrderFold(
        FoldFun<Accumulator> fun,
        Accumulator acc) const
    {
        PostOrderTraverse(
            [fun, &acc](const Data& dat) {
                acc = fun(dat, acc);
            }
        );

        return acc;
    }


    /* ************************************************************************** */

}
