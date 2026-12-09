include config.mk

CC = g++
FLAGS = -std=c++17 -Wall -I"$(SFML_DIR)/include" -Iinclude
LDFLAGS = -L"$(SFML_DIR)/lib"
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio



OBJS = main.o game.o menuscreen.o player.o weapon.o bullet.o enemy.o timer.o roundManager.o healthbar.o world.o chunk.o hud.o noise.o twister.o object.o renderer.o assetManager.o button.o skeleton.o bone.o animation.o dialogueBox.o upgradeScreen.o

# Header groups: each lists a header plus every header it includes (directly or indirectly)
PLAYER_H = include/player.h $(WEAPON_H) include/timer.h include/healthbar.h include/renderer.h include/assetManager.h include/animation.h
WEAPON_H = include/weapon.h include/weaponData.h include/weaponTemplates.h include/assetManager.h
OBJECT_H = include/object.h include/objectData.h include/objectTemplates.h include/assetManager.h

SKELETON_H = include/skeleton.h include/bone.h include/skeletonTemplates.h
ENEMY_H  = include/enemy.h include/enemyData.h include/enemyTemplates.h $(PLAYER_H) include/renderer.h $(SKELETON_H)
GAME_H   = include/game.h $(ENEMY_H) include/menuscreen.h include/screen.h include/constants.h include/world.h include/hud.h include/twister.h include/bullet.h include/roundManager.h include/button.h include/dialogueBox.h include/upgradeScreen.h include/GameContext.h


%.o:
	$(CC) $(FLAGS) -c $< -o $@

game: $(OBJS)
	$(CC) $^ -o $@ $(LDFLAGS) $(LDLIBS)


debug: $(OBJS)
	$(CC) $^ -o gameDebug.exe $(LDFLAGS) $(LDLIBS) -g -D_GLIBCXX_DEBUG

main.o: src/main.cpp $(GAME_H)

game.o: src/game.cpp $(GAME_H)

menuscreen.o: src/menuscreen.cpp include/menuscreen.h include/screen.h

player.o: src/player.cpp $(PLAYER_H) include/constants.h

weapon.o: src/weapon.cpp $(WEAPON_H) include/timer.h include/constants.h

bullet.o: src/bullet.cpp include/bullet.h

enemy.o: src/enemy.cpp $(ENEMY_H) include/constants.h

timer.o: src/timer.cpp include/timer.h

animation.o: src/animation.cpp include/animation.h

roundManager.o: src/roundManager.cpp include/roundManager.h include/timer.h

healthbar.o: src/healthbar.cpp include/healthbar.h include/player.h

world.o: src/world.cpp include/world.h include/chunk.h $(GAME_H)

chunk.o: src/chunk.cpp include/chunk.h include/noise.h include/constants.h $(GAME_H) include/twister.h $(OBJECT_H)

noise.o: src/noise.cpp include/noise.h

hud.o: src/hud.cpp include/hud.h include/healthbar.h

dialogueBox.o: src/dialogueBox.cpp include/dialogueBox.h include/renderer.h include/constants.h

upgradeScreen.o: src/upgradeScreen.cpp include/upgradeScreen.h include/GameContext.h include/assetManager.h include/renderer.h include/twister.h

twister.o: src/twister.cpp include/twister.h

object.o: src/object.cpp $(OBJECT_H)

renderer.o: src/renderer.cpp include/renderer.h

assetManager.o: src/assetManager.cpp include/assetManager.h

skeleton.o: src/skeleton.cpp include/skeleton.h include/bone.h

bone.o: src/bone.cpp include/bone.h

button.o: src/button.cpp include/button.h

run: game
	.\game.exe
