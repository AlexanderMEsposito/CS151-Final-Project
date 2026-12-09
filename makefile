include config.mk

CC = g++
FLAGS = -std=c++17 -Wall -I"$(SFML_DIR)/include" -Iinclude
LDFLAGS = -L"$(SFML_DIR)/lib"
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio



# all .o files go in the obj folder
OBJDIR = obj
OBJS = $(addprefix $(OBJDIR)/, main.o game.o menuscreen.o player.o weapon.o bullet.o enemy.o timer.o roundManager.o healthbar.o world.o chunk.o hud.o noise.o twister.o object.o renderer.o assetManager.o button.o skeleton.o bone.o animation.o dialogueBox.o upgradeScreen.o)

# Header groups: each lists a header plus every header it includes (directly or indirectly)
PLAYER_H = include/player.h $(WEAPON_H) include/timer.h include/healthbar.h include/renderer.h include/assetManager.h include/animation.h
WEAPON_H = include/weapon.h include/weaponData.h include/weaponTemplates.h include/assetManager.h include/bullet.h
OBJECT_H = include/object.h include/objectData.h include/objectTemplates.h include/assetManager.h

SKELETON_H = include/skeleton.h include/bone.h include/skeletonTemplates.h
ENEMY_H  = include/enemy.h include/enemyData.h include/enemyTemplates.h $(PLAYER_H) include/renderer.h $(SKELETON_H)
GAME_H   = include/game.h $(ENEMY_H) include/menuscreen.h include/screen.h include/constants.h include/world.h include/hud.h include/twister.h include/bullet.h include/roundManager.h include/button.h include/dialogueBox.h include/upgradeScreen.h include/GameContext.h include/chunk.h $(OBJECT_H)


$(OBJDIR)/%.o: | $(OBJDIR)
	$(CC) $(FLAGS) -c $< -o $@

game: $(OBJS)
	$(CC) $^ -o $@ $(LDFLAGS) $(LDLIBS)


debug: $(OBJS)
	$(CC) $^ -o gameDebug.exe $(LDFLAGS) $(LDLIBS) -g -D_GLIBCXX_DEBUG

$(OBJDIR)/main.o: src/main.cpp $(GAME_H)

$(OBJDIR)/game.o: src/game.cpp $(GAME_H)

$(OBJDIR)/menuscreen.o: src/menuscreen.cpp include/menuscreen.h include/screen.h

$(OBJDIR)/player.o: src/player.cpp $(PLAYER_H) include/constants.h

$(OBJDIR)/weapon.o: src/weapon.cpp $(WEAPON_H) include/timer.h include/constants.h

$(OBJDIR)/bullet.o: src/bullet.cpp include/bullet.h

$(OBJDIR)/enemy.o: src/enemy.cpp $(ENEMY_H) include/constants.h

$(OBJDIR)/timer.o: src/timer.cpp include/timer.h

$(OBJDIR)/animation.o: src/animation.cpp include/animation.h

$(OBJDIR)/roundManager.o: src/roundManager.cpp include/roundManager.h include/timer.h

$(OBJDIR)/healthbar.o: src/healthbar.cpp include/healthbar.h include/player.h

$(OBJDIR)/world.o: src/world.cpp include/world.h include/chunk.h $(GAME_H)

$(OBJDIR)/chunk.o: src/chunk.cpp include/chunk.h include/noise.h include/constants.h $(GAME_H) include/twister.h $(OBJECT_H)

$(OBJDIR)/noise.o: src/noise.cpp include/noise.h

$(OBJDIR)/hud.o: src/hud.cpp include/hud.h include/healthbar.h

$(OBJDIR)/dialogueBox.o: src/dialogueBox.cpp include/dialogueBox.h include/renderer.h include/constants.h

$(OBJDIR)/upgradeScreen.o: src/upgradeScreen.cpp include/upgradeScreen.h include/GameContext.h include/assetManager.h include/renderer.h include/twister.h

$(OBJDIR)/twister.o: src/twister.cpp include/twister.h

$(OBJDIR)/object.o: src/object.cpp $(OBJECT_H) $(PLAYER_H) include/weaponTemplates.h

$(OBJDIR)/renderer.o: src/renderer.cpp include/renderer.h

$(OBJDIR)/assetManager.o: src/assetManager.cpp include/assetManager.h

$(OBJDIR)/skeleton.o: src/skeleton.cpp include/skeleton.h include/bone.h

$(OBJDIR)/bone.o: src/bone.cpp include/bone.h

$(OBJDIR)/button.o: src/button.cpp include/button.h

# make the obj folder if it is missing
$(OBJDIR):
	mkdir $(OBJDIR)

run: game
	.\game.exe
