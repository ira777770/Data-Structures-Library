
#include "mappable.hpp"

    namespace lasd {

        /* ************************************************************************** */

       //------------- PRE ORDER ---------------------

        template <typename Data>
        inline void PreOrderMappableContainer<Data>::Map(MapFun fun) {
            PreOrderMap(fun);
        }

        //------------- POST ORDER ---------------------

        template <typename Data>
        inline void PostOrderMappableContainer<Data>::Map(MapFun fun) {
            PostOrderMap(fun);
        }

        
        /* ************************************************************************** */

    }


