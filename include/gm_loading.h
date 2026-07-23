#ifndef GM_LOADING_H
#define GM_LOADING_H

#include "gm_scene.h"
#include "bn_sprite_ptr.h"
#include "bn_vector.h"

namespace gm
{
    class Loading
    {
        public:
            void execute(Scene next_scene);

        private:
            bn::vector<bn::sprite_ptr,32> points;
    };
}

#endif