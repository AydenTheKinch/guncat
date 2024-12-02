#include <stdexcept>

#include "weapon_system.hpp"
#include "engine/tiny_ecs_registry.hpp"
#include "bullet_system.hpp"
#include "HUD/hud_system.hpp"
#include "renderer/particle_system.hpp"

#include <SDL.h>
#include <SDL_mixer.h>
#include "world/world_system.hpp"

WeaponSystem weapon_system;

constexpr vec2 reloaded_text_offset = { 12, -87 };

WeaponSystem::WeaponSystem():
	recoil_timer(20.0f), // Initialize recoil_timer
	recoil_distance(200.0f) // Initialize recoil_distance

{
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) == -1)
	{
		fprintf(stderr, "Failed to open audio device");
	}
	gunshot_sound = Mix_LoadWAV(audio_path("gunshot_sound.wav").c_str());
	empty_mag_sound = Mix_LoadWAV(audio_path("mag_empty_sound.wav").c_str());
	weapon_reload_sound = Mix_LoadWAV(audio_path("weapon_reload_sound.wav").c_str());
	grenade_explosion = Mix_LoadWAV(audio_path("grenade_explosion.wav").c_str());
	grenade_launcher_fire_sound = Mix_LoadWAV(audio_path("grenade_launcher_fire_sound.wav").c_str());
}

// setter for equipped_weapon
void WeaponSystem::set_equipped_weapon(Entity weapon)
{
	if (equipped_weapon != Entity() && registry.motions.has(equipped_weapon))
	{
		registry.motions.get(equipped_weapon).position = vec2(-1000, -1000); // Move off-screen

		Weapon &old_weapon = registry.weapons.get(equipped_weapon);
		if(registry.motions.has(old_weapon.bullet_reload_entity))
		{
			Motion &bullet_reload_motion = registry.motions.get(old_weapon.bullet_reload_entity);
			bullet_reload_motion.position = vec2(-1000, -1000);
		}
	}

	equipped_weapon = weapon;
}

void WeaponSystem::set_crosshair(Entity crosshair_entity) {

	crosshair = crosshair_entity;
}

// getter for equipped_weapon
Entity WeaponSystem::get_equipped_weapon() const
{
	return equipped_weapon;
}

// update the weapon's position based on the player's
void WeaponSystem::updateWeaponPosition(Entity weapon, Entity player)
{

	if (registry.motions.has(weapon) && registry.motions.has(player))
	{
		Motion &player_motion = registry.motions.get(player);
		Motion &weapon_motion = registry.motions.get(weapon);
		Weapon &weapon_component = registry.weapons.get(weapon);
		weapon_motion.position = player_motion.position + weapon_component.offsets; // apply offset
	}
}

// update the weapon's angle
void WeaponSystem::updateWeaponAngle(Entity weapon, float angle)
{
	if (registry.motions.has(weapon))
	{
		Motion &weapon_motion = registry.motions.get(weapon);
		weapon_motion.angle = angle;
	}
}

void WeaponSystem::fire_weapon(Motion &motion, Crosshair & ch) {
	Weapon &weapon = registry.weapons.get(equipped_weapon);

	if (weapon.round_count > 0 && weapon.reload_active == false)
	{

		// change player motion.velocity based on direction

		// if movement is in same direction as velocity, add, if not, reset, then add
		//if (ch.direction.x * motion.velocity.x < 0)
		//{
		//	motion.velocity.x += ch.direction.x * -1.0f * weapon.recoil;
		//}
		//else
		//{
		//	motion.velocity.x = ch.direction.x * -1.0f * weapon.recoil;
		//}
		//if (ch.direction.y * motion.velocity.y < 0)
		//{
		//	motion.velocity.y += ch.direction.y * -1.0f * weapon.recoil;
		//}
		//else
		//{
		//	motion.velocity.y = ch.direction.y * -1.0f * weapon.recoil;
		//}

		motion.velocity += ch.direction * -1.0f * weapon.recoil;
		std::cout << "Fire! " << std::endl;
		weapon.round_count -= 1;
		//HUD_system.updateBulletHUD(weapon.round_count, weapon.reload_active);
		std::cout << "Mag capacity :" << weapon.round_count << "/" << weapon.magazine_capactity << std::endl;
		if (weapon.weapon_type == RIFLE)
		{
			Mix_PlayChannel(-1, gunshot_sound, 0);
			bullet_system.spawn_bullet(BulletType::ROUND_BULLET);
		}
		else if (weapon.weapon_type == GRENADE_LAUNCHER)
		{
			Mix_PlayChannel(-1, grenade_launcher_fire_sound, 0);
			bullet_system.spawn_bullet(BulletType::GRENADE, 1000);
		}

		
	}
	else if (weapon.reload_active == false)
	{
		//Mix_PlayChannel(-1, empty_mag_sound, 0);
		//std::cout << "Mag empty " << std::endl;
		//reload_weapon();
	}
}

void WeaponSystem::reload_weapon(Weapon &weapon)
{
	//Weapon &weapon = registry.weapons.get(equipped_weapon);
	if (weapon.reload_active == false && (weapon.round_count != weapon.magazine_capactity))
	{
		Entity &bullet_reload_entity = weapon.bullet_reload_entity;
		std::cout << "reload active" << std::endl;
		weapon.reload_active = true;
		bullet_reload_entity = Entity();
		Motion &weapon_motion = registry.motions.get(equipped_weapon);
		Motion &bullet_motion = registry.motions.emplace(bullet_reload_entity);
		bullet_motion.position = weapon_motion.position;
		bullet_motion.angle = 3/2 * M_PI;
		bullet_motion.velocity = { 0, 0 };
		bullet_motion.scale = { 40, 20 };
		registry.renderRequests.emplace(bullet_reload_entity, RenderRequest{ TEXTURE_ASSET_ID::BULLET_LONG, EFFECT_ASSET_ID::TEXTURED, GEOMETRY_BUFFER_ID::SPRITE });
		registry.texts.emplace(bullet_reload_entity);
		Mix_PlayChannel(-1, weapon_reload_sound, 0);
	}


}

void WeaponSystem::step(float elapsed_ms, WorldSystem &world)
{
	for(auto it = reloaded_text_entities.begin(); it != reloaded_text_entities.end();)
	{
		if(!registry.motions.has(static_cast<Entity>(*it)))
		{
			it = reloaded_text_entities.erase(it);
			continue;
		}

		Entity reloaded_text_entity = static_cast<Entity>(*it);
		Motion &reloaded_text_motion = registry.motions.get(reloaded_text_entity);
		reloaded_text_motion.position = registry.motions.get(equipped_weapon).position + reloaded_text_offset;

		Timer &timer = registry.timers.get(reloaded_text_entity);
		timer.counter_ms -= elapsed_ms;
		if (timer.counter_ms <= 0)
		{
			registry.remove_all_components_of(reloaded_text_entity);
			it = reloaded_text_entities.erase(it);
		}
		else
		{
			++it;
		}
	}

	for (Entity &entity : registry.weapons.entities)
	{
		Weapon &weapon = registry.weapons.get(entity);
		// Reload functionality
		if (weapon.reload_active == true)
		{

			weapon.reload_timer -= elapsed_ms;
			// std::cout << weapon.reload_timer << std::endl;
			Entity bullet_reload_entity = weapon.bullet_reload_entity;

			Motion &weapon_motion = registry.motions.get(equipped_weapon);
			//Entity &crosshair = registry.crosshairs.entities[0];
			//std::cout << "weapon cross hair:" << crosshair << std::endl;
			Crosshair &crosshair_component = registry.crosshairs.get(crosshair);
			Motion &bullet_motion = registry.motions.get(bullet_reload_entity);

			bullet_motion.position = weapon_motion.position;

			float progress =
				3.f / 2.f * M_PI + (weapon.reload_time_ms - weapon.reload_timer) / weapon.reload_time_ms * 2.f * M_PI;

			bullet_motion.angle = progress;

			if (weapon.reload_timer <= 0)
			{
				Entity reloaded_text_entity = Entity();
				reloaded_text_entities.insert(reloaded_text_entity);
				Motion &reloaded_text_motion = registry.motions.emplace(reloaded_text_entity);
				reloaded_text_motion.position = weapon_motion.position + reloaded_text_offset;
				reloaded_text_motion.angle = 0;
				reloaded_text_motion.velocity = {0, 0};
				reloaded_text_motion.scale = {190, 35};
				registry.renderRequests.emplace(reloaded_text_entity,
												RenderRequest{TEXTURE_ASSET_ID::RELOADED_TEXT,
															  EFFECT_ASSET_ID::TEXTURED, GEOMETRY_BUFFER_ID::SPRITE});
				registry.timers.emplace(reloaded_text_entity, Timer{1000});
				registry.texts.emplace(reloaded_text_entity);

				weapon.round_count = weapon.magazine_capactity;
				// HUD_system.updateBulletHUD(weapon.round_count, weapon.reload_active);
				weapon.reload_active = false;
				weapon.reload_timer = weapon.reload_time_ms;
				registry.motions.remove(bullet_reload_entity);
			}
		}
		if (weapon.weapon_type == RIFLE && weapon.round_count == 0)
		{
			reload_weapon(weapon);
		}
		if (weapon.weapon_type == GRENADE_LAUNCHER && weapon.round_count == 0)
		{
			if (registry.grenades.entities.size() == 0)
			{
				reload_weapon(weapon);
			}
			
		}
	}
	
	
	

	Entity player = registry.players.entities[0];
	Motion &player_motion = registry.motions.get(player);

	for (Entity entity : registry.grenades.entities)
	{
		//std::cout << "2" << std::endl;
		Timer &timer = registry.timers.get(entity);
		Grenade &grenade = registry.grenades.get(entity);
		Animation &anim = registry.animations.get(entity);
		Motion &motion = registry.motions.get(entity);
		
		
		float speed = sqrt(motion.velocity.x * motion.velocity.x + motion.velocity.y * motion.velocity.y);
		motion.angular_velocity = std::min(speed * 0.001f, 360.0f);
		if (motion.velocity.x > 0)
		{
			motion.angle += motion.angular_velocity;
		}
		else
		{
			motion.angle -= motion.angular_velocity;
		}
		
		if (timer.time_left_ms > 0)
		{
			timer.time_left_ms -= elapsed_ms;
		}
		else if (timer.time_left_ms <= 0 && anim.type != EXPLODE)
		{
			
	
			anim.type = EXPLODE;
			std::cout << anim.type << std::endl;
			motion.velocity = {0, 0};
			Mix_PlayChannel(-1, grenade_explosion, 0);
			float distance = glm::length(player_motion.position - motion.position);
			vec2 difference = player_motion.position - motion.position;
			vec2 normal_vector = normalize(difference);
			float SAFE_DISTANCE = 500.f;
			if (distance < SAFE_DISTANCE)
			{
				float distance_factor = 1 - (distance / SAFE_DISTANCE);
				std::cout << distance_factor << std::endl;
				player_motion.velocity += normal_vector * 2800.f * distance_factor;
			}
			for (Entity enemy : registry.enemies.entities)
			{
				Motion &enemy_motion = registry.motions.get(enemy);
				Health &enemy_health = registry.healths.get(enemy);
				auto &enemy_info = registry.enemies.get(enemy);
				float distance = glm::length(enemy_motion.position - motion.position);
				// vec2 difference = player_motion.position - motion.position;
				std::cout << "Enemy health: " << enemy_health.health << ", Distance: " << distance << std::endl;
				if (distance < SAFE_DISTANCE)
				{
					int damage = 1;
					if (distance < 200.f)
					{
						damage = 3;
					}
					else if (distance < 350.f)
					{
						damage = 2;
					}
					enemy_health.health -= damage;
					if (enemy_info.enemy_type == ENEMY_TYPE::BOSS)
					{
						HUD_system.updateBossHealthBar(enemy_health.health, 5);
					}
					else if (enemy_info.enemy_type == ENEMY_TYPE::BULLET)
					{
						continue;
					}
					if (enemy_health.health <= 0)
					{
						//auto &anim = registry.animations.get(enemy);
						//anim.type = DEATH;

						world.addDeathTimer(enemy);
						if (enemy_info.enemy_type == ENEMY_TYPE::BOSS)
						{
							ParticleSystem::spawnParticles(registry.motions.get(enemy).position,
														   vec2(0.f, -1600.f), vec2(15.f, 15.f), 3000,
														   vec3(0.455, 0.851, 0.365), 120, 90.f);
							HUD_system.removeBossHealthBar();
							if (registry.endGameTriggers.entities.empty())
							{
								// Create an EndGameTrigger entity at the boss's position
								vec2 boss_position = registry.motions.get(enemy).position;
								world.createEndGameTrigger(boss_position);
							}
						}
						else if (enemy_info.enemy_type != ENEMY_TYPE::BOSS)
						{
							registry.remove_all_components_of(enemy_info.health_bar_inner);
							registry.remove_all_components_of(enemy_info.health_bar_outer);
						}
						//registry.remove_all_components_of(enemy); // TODO: need this to clean up dead entities
					}
				}
			}

		}
		if (grenade.exploded == true)
		{
			registry.remove_all_components_of(entity);
		}



	}

}
