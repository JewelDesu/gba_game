#include "gm_loading.h"

#include "bn_core.h"
#include "bn_log.h"
#include "bn_keypad.h"
#include "bn_string.h"
#include "bn_fixed_point.h"
#include "bn_sprite_ptr.h"
#include "bn_camera_ptr.h"
#include "bn_regular_bg_ptr.h"
#include "bn_affine_bg_ptr.h"
#include "bn_sprite_animate_actions.h"
#include "bn_random.h"
#include "bn_sprite_text_generator.h"


#include "gm_scene.h"
#include "gm_globals.h"


#include "bn_sprite_items_banana.h"
#include "bn_sprite_items_apple.h"
#include "bn_regular_bg_items_grasslands_loading.h"
#include "gm_small_sprite_font.h"


namespace gm
{
    void Loading::execute(Scene next_scene)
    {
        bn::fixed_point init_pos = bn::fixed_point(0, 0);
        
        
        bn::sprite_ptr banana1 = bn::sprite_items::banana.create_sprite(init_pos.x(), init_pos.y()+35);
        bn::sprite_ptr apple1 = bn::sprite_items::apple.create_sprite(-20, init_pos.y()+40);

        banana1.set_horizontal_scale(2);
        banana1.set_vertical_scale(2);

        apple1.set_horizontal_scale(2);
        apple1.set_vertical_scale(2);
        
        bn::sprite_animate_action<6> action1 = bn::create_sprite_animate_action_forever(
                        banana1, 3, bn::sprite_items::banana.tiles_item(), 8,9,4,5,6,7);
        
        bn::sprite_animate_action<6> action2 = bn::create_sprite_animate_action_forever(
                        apple1, 3, bn::sprite_items::apple.tiles_item(), 8,9,4,5,6,7);



        bn::camera_ptr camera = bn::camera_ptr::create(init_pos.x()+100, init_pos.y());

        
        bn::regular_bg_ptr map = bn::regular_bg_items::grasslands_loading.create_bg(100, 256);

        const constexpr int points_x = 67;
        const constexpr int points_y = -74;
        
        bn::sprite_text_generator small_text_generator(gm::small_sprite_font);
        small_text_generator.set_bg_priority(1);
        small_text_generator.set_left_alignment();
        

        
        banana1.set_camera(camera);
        apple1.set_camera(camera);

        map.set_camera(camera);

        gm::points loading_points;
        if(globals::savegame.points > 0)
        {
            loading_points.set_points(globals::savegame.points);
            small_text_generator.generate(points_x, points_y, "Points:", points);
        }

        for(int i = 0; i < 220; ++i)
        {
            banana1.set_x(banana1.x() + 1.5);
            apple1.set_x(apple1.x() + 1.2);

            action1.update();
            action2.update();
            bn::core::update();
        }
    }
}