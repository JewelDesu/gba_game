#include "gm_intro.h"

#include "bn_core.h"
#include "bn_regular_bg_position_hbe_ptr.h"
#include "bn_display.h"
#include "bn_camera_ptr.h"
#include "bn_fixed_point.h"
#include "bn_keypad.h"
#include "bn_math.h"
#include "bn_sprite_ptr.h"
#include "bn_sprite_animate_actions.h"
#include "bn_blending_actions.h"
#include "bn_log.h"

#include "bn_regular_bg_items_intro_bg.h"
#include "bn_sprite_items_banana.h"
#include "bn_sprite_items_apple.h"
#include "bn_sprite_items_glorp_smol.h"


namespace gm
{

    bn::fixed loop_intro(bn::fixed number, bn::fixed increment)
    {
        number += increment;
        if(number > 256)
        {
            return 0;
        }
        else 
        {
            return number;
        }
    }

    Intro::Intro ()
    {

    }

    Scene Intro::execute()
    {

        bn::regular_bg_ptr regular_bg = bn::regular_bg_items::intro_bg.create_bg(0, 0);
        bn::fixed_point init_pos = bn::fixed_point(0, 0);
        bn::camera_ptr camera = bn::camera_ptr::create(0,0);

        bn::sprite_ptr banana1 = bn::sprite_items::banana.create_sprite(29, init_pos.y()+50);
        bn::sprite_ptr apple1 = bn::sprite_items::apple.create_sprite(40, init_pos.y()+64);
        bn::sprite_ptr glorp = bn::sprite_items::glorp_smol.create_sprite(40, init_pos.y());

        banana1.set_horizontal_flip(true);
        apple1.set_horizontal_flip(true);
        glorp.set_horizontal_flip(true);

        regular_bg.set_blending_enabled(true);
        banana1.set_blending_enabled(true);
        apple1.set_blending_enabled(true);
        glorp.set_blending_enabled(true);

        //glorp.set_shear(1);

        bn::sprite_animate_action<6> banana_action = bn::create_sprite_animate_action_forever(
                        banana1, 4, bn::sprite_items::banana.tiles_item(), 8,9,4,5,6,7);
        
        bn::sprite_animate_action<6> apple_action = bn::create_sprite_animate_action_forever(
                        apple1, 4, bn::sprite_items::apple.tiles_item(), 8,9,4,5,6,7);

        bn::array<bn::fixed, bn::display::height()> horizontal_deltas;
        bn::regular_bg_position_hbe_ptr horizontal_hbe =
                bn::regular_bg_position_hbe_ptr::create_horizontal(regular_bg, horizontal_deltas);


        banana1.set_camera(camera);
        apple1.set_camera(camera);
        glorp.set_camera(camera);

        regular_bg.set_camera(camera);

        bn::fixed layer_1 = 0;
        bn::fixed layer_2 = 0;  
        bn::fixed layer_3 = 0;
        bn::fixed layer_4 = 0;
        bn::fixed start_amp = 0;
        bn::fixed start_y = init_pos.y();

        int timer = 0;

        

        bn::blending::set_fade_alpha(1);

        bn::blending_fade_alpha_to_action fade_action(120, 0);        

        while(!(bn::keypad::any_pressed() && timer > 60))
        {
            if(!fade_action.done())
            {
                fade_action.update();
            }
            ++timer;
            layer_1 = loop_intro(layer_1, 0.2);
            layer_2 = loop_intro(layer_2, 0.3);
            layer_3 = loop_intro(layer_3, 0.5);
            layer_4 = loop_intro(layer_4, 0.1);

            // banana1.set_x(banana1.x() + 1.5);
            // apple1.set_x(apple1.x() + 1.2);

            start_amp += 6;
            if(start_amp >= 360){
                start_amp = 0;
            }

            glorp.set_y(start_y + bn::degrees_lut_sin(start_amp*1)*6);

            for(int index = 0, limit = 160; index < limit; ++index)
            {
                if( index > 105)
                {
                    horizontal_deltas[index] = layer_1 * (-1);
                } 
                else if(index > 90)
                {
                    horizontal_deltas[index] = layer_2 * (-1);
                }
                else if(index > 0)
                {
                    horizontal_deltas[index] = layer_3 * (-1);
                }
                else 
                {
                    horizontal_deltas[index] = layer_4 * (-1);
                }
            }

            horizontal_hbe.reload_deltas_ref();
            banana_action.update();
            apple_action.update();
            
            bn::core::update();
        }
        bn::blending::set_fade_alpha(0);


        if(bn::keypad::any_pressed())
        {
            BN_LOG("bingus");
            fade_action = bn::blending_fade_alpha_to_action(90, 1);

            while(!fade_action.done())
            {
                fade_action.update();
                bn::core::update();

                banana1.set_x(banana1.x() - 1.5);
                apple1.set_x(apple1.x() - 1.2);
                glorp.set_x(glorp.x() - 1.1);

                layer_1 = loop_intro(layer_1, 0.4);
                layer_2 = loop_intro(layer_2, 0.5);
                layer_3 = loop_intro(layer_3, 0.7);
                layer_4 = loop_intro(layer_4, 0.3);

                for(int index = 0, limit = 160; index < limit; ++index)
                {
                    if( index > 105)
                    {
                        horizontal_deltas[index] = layer_1 * (-1);
                    } 
                    else if(index > 90)
                    {
                        horizontal_deltas[index] = layer_2 * (-1);
                    }
                    else if(index > 0)
                    {
                        horizontal_deltas[index] = layer_3 * (-1);
                    }
                    else 
                    {
                        horizontal_deltas[index] = layer_4 * (-1);
                    }
                }

                horizontal_hbe.reload_deltas_ref();
                banana_action.update();
                apple_action.update();
            }
            bn::blending::set_fade_alpha(0);
        }


        return Scene::TITLE;
    }
} 
