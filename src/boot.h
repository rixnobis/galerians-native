#pragma once

#include "effects.h"
#include "projector.h"

namespace game {

// Defined where their ports are: what the start of the game goes through.
void openStreams();
void openArchives();
void loadPlayersOwn54();
void prepareStatus();
void setUpGame();

}  // namespace game
