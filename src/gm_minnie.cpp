#include "gm_minnie.h"


#include "bn_core.h"
#include "bn_fixed_point.h"
#include "bn_regular_bg_ptr.h"
#include "bn_camera_ptr.h"
#include "bn_affine_bg_ptr.h"
#include "bn_unique_ptr.h"
#include "bn_math.h"
#include "bn_keypad.h"
#include "bn_optional.h"
#include "bn_blending_actions.h"
#include "bn_sprite_ptr.h"
#include "bn_camera_ptr.h"

#include "gm_level.h"
#include "gm_gun.h"
#include "gm_enemy_gun.h"
#include "gm_npc.h"
#include "gm_npc_type.h"

#include "bn_affine_bg_items_minnies_map2.h"
#include "bn_regular_bg_items_minnies_bg.h"
#include "bn_regular_bg_items_cloud_cover_1.h"
#include "bn_music_items.h"
#include "bn_music_actions.h"
#include "bn_sound_items.h"
#include "gm_small_sprite_font.h"
#include "bn_sprite_items_cave_opening.h"
#include "bn_sprite_items_gun.h"
#include "bn_fixed_rect.h"



namespace gm
{
    Minnie::Minnie(Player& player):
    _player(&player)
    {

    }

    Scene Minnie::execute(bn::fixed_point spawn_location)
    {
        bn::camera_ptr camera = bn::camera_ptr::create(spawn_location.x(), spawn_location.y());
        bn::music_items::cats_at_play.play();
        bn::music::set_volume(0.3);

        bn::sprite_text_generator text_generator(small_sprite_font);

        bn::affine_bg_ptr map = bn::affine_bg_items::minnies_map2.create_bg(512, 512); 
        bn::regular_bg_ptr map_bg = bn::regular_bg_items::minnies_bg.create_bg(512, 512);

        bn::optional<bn::sprite_ptr> _sprite = bn::sprite_items::cave_opening.create_sprite(1004, 52);
    
        _sprite.value().set_camera(camera);
        _sprite.value().set_bg_priority(3);

        map_bg.set_priority(3);
        map.set_priority(2);
        gm::Level level = gm::Level(map);

        map.set_camera(camera);

        // gun pickup, only spawned until it has been collected
        const bn::fixed_point gun_pickup_pos(272, 760);
        bn::optional<bn::sprite_ptr> gun_pickup;
        if(!globals::savegame.has_gun())
        {
            gun_pickup = bn::sprite_items::gun.create_sprite(gun_pickup_pos);
            gun_pickup->set_camera(camera);
            gun_pickup->set_bg_priority(1);
        }

        bn::optional<bn::sprite_scale_to_action> scale_action;
        bn::optional<bn::blending_fade_alpha_to_action> intensity_action;

        // Npc bananacat = Npc(bn::fixed_point(520, 933), camera, NPC_TYPE::BANANACAT, text_generator);
        // bananacat.set_map(map);
        // bananacat.set_level(level);
        // bananacat.set_following(true);
        
        bn::unique_ptr<bn::vector<Enemy, 16>> enemies(new bn::vector<Enemy, 16>());
        enemies -> push_back(Enemy(camera, map, 383, 951, ENEMY_TYPE::SLIME, 5));
        enemies -> push_back(Enemy(camera, map, 674, 935, ENEMY_TYPE::SLIME, 5));
        enemies -> push_back(Enemy(camera, map, 566, 799, ENEMY_TYPE::SLIME, 5));
        enemies -> push_back(Enemy(camera, map, 580, 639, ENEMY_TYPE::SLIME, 5));
        enemies -> push_back(Enemy(camera, map, 326, 479, ENEMY_TYPE::SLIME, 5));
        enemies -> push_back(Enemy(camera, map, 142, 311, ENEMY_TYPE::SLIME, 5));
        enemies -> push_back(Enemy(camera, map, 453, 271, ENEMY_TYPE::SLIME, 5));
        enemies -> push_back(Enemy(camera, map, 908, 279, ENEMY_TYPE::SLIME, 5));
        enemies -> push_back(Enemy(camera, map, 549, 135, ENEMY_TYPE::SLIME, 5));
        enemies -> push_back(Enemy(camera, map, 127, 175, ENEMY_TYPE::SLIME, 5));

        enemies -> push_back(Enemy(camera, map, 97, 117, ENEMY_TYPE::GOOMBA, 5));
        enemies -> push_back(Enemy(camera, map, 390, 791, ENEMY_TYPE::GOOMBA, 5));
        enemies -> push_back(Enemy(camera, map, 380, 719, ENEMY_TYPE::GOOMBA, 5));
        enemies -> push_back(Enemy(camera, map, 590, 679, ENEMY_TYPE::GOOMBA, 5));
        enemies -> push_back(Enemy(camera, map, 700, 471, ENEMY_TYPE::GOOMBA, 5));
        enemies -> push_back(Enemy(camera, map, 720, 287, ENEMY_TYPE::GOOMBA, 5));

        bn::vector<Coin, 16> coins = {};
        coins.push_back(Coin(camera, 383, 941, COIN_TYPE::BANANA));
        coins.push_back(Coin(camera, 622, 789, COIN_TYPE::BANANA));
        coins.push_back(Coin(camera, 583, 629, COIN_TYPE::BANANA));
        coins.push_back(Coin(camera, 326, 469, COIN_TYPE::BANANA));
        coins.push_back(Coin(camera, 143, 301, COIN_TYPE::BANANA));
        coins.push_back(Coin(camera, 743, 173, COIN_TYPE::BANANA));
        coins.push_back(Coin(camera, 127, 165, COIN_TYPE::BANANA));

        coins.push_back(Coin(camera, 943, 943, COIN_TYPE::BANANA_GEM));
        coins.push_back(Coin(camera, 71, 575, COIN_TYPE::BANANA_GEM));
        coins.push_back(Coin(camera, 615, 175, COIN_TYPE::BANANA_GEM));
        coins.push_back(Coin(camera, 391, 311, COIN_TYPE::BANANA_GEM));


        _player -> spawn(spawn_location, camera, map, *enemies, coins);
        _player -> set_healthbar_visibility(true);
        //_player -> set_points_visibility(true);
        Gun bullets;
        globals::savegame.stage_name = Scene::MINNIE;

        while(true)
        {
            if(_player -> hp() < 1)
            {
                //bn::sound_items::banana_cat_cry2.play();
                bn::sound_items::death_pollo.play();
                _player -> death();
                return Scene::DEATH;
            }
            if(gm::globals::menu)
            {
                _player -> delete_data();
                gm::globals::menu = false;
                return Scene::TITLE;
            }

            for(Enemy& enemy : *enemies)
            {
                enemy.update_cooldowns();
                if(bn::abs(enemy.pos().x() - camera.x()) < 210 && bn::abs(enemy.pos().y() - camera.y()) < 120)
                {
                    enemy.update_pos_enemy(_player->pos(), enemy_bullets);
                }
                else 
                {
                    enemy.set_visible(false);
                }
            }
            enemy_bullets.enemy_update_projectiles(map, level);

            // if(bananacat.check_trigger(_player->pos()))
            // {
            //     if(bn::keypad::up_pressed())
            //     {
            //         _player -> set_dialog(true);
            //         bananacat.talk();
            //     }
            //     else if(!bananacat.is_talking())
            //     {
            //         _player -> set_dialog(false);
            //     }
            // } 
            // else 
            // {
            //     _player -> set_dialog(false);
            // }
            // if(!bananacat.is_talking())
            // {
            //     bananacat.update_follow(_player->pos());
            // }
            // bananacat.update();

            if(_player -> pos().y() > 1000)
            {
                _player -> set_hp(0);
            }

            _player -> update_pos(map, level, bullets, camera, *enemies,enemy_bullets);
            _player -> apply_animation_state();

            if(gun_pickup.has_value())
            {
                bn::fixed_rect player_rect(_player->pos(), bn::fixed_size(16, 16));
                bn::fixed_rect gun_rect(gun_pickup_pos, bn::fixed_size(16, 16));
                if(player_rect.intersects(gun_rect))
                {
                    gun_pickup.reset();
                    bn::sound_items::pop1.play();
                    _player -> unlock_gun();
                    gm::gui gui;
                    gui.textbox("You found a gun! Press L to switch weapon");
                }
            }
            
            // start the exit fade once, when the player reaches the cave opening
            if(!intensity_action.has_value() && bn::abs(_player->pos().y() - 48) < 8 && _player->pos().x() > 980){
                _player->set_healthbar_visibility(false);
                //_player->set_blending_enabled(true);
                _sprite -> set_blending_enabled(true);
                map.set_blending_enabled(true);
                map_bg.set_blending_enabled(true);
                intensity_action = bn::blending_fade_alpha_to_action(60, 1);
            }

            if(intensity_action.has_value()){
                if(!intensity_action.value().done()){
                    intensity_action.value().update();
                }
                else
                {
                    bn::blending::set_fade_alpha(0);
                    globals::savegame.health = _player->hp();
                    globals::savegame.points = _player->points();
                    globals::savegame._pos = bn::fixed_point(169, 631);

                    _player->delete_data();
                    return Scene::THIRD;
                }
            }

            bn::core::update();
        }
    }
}