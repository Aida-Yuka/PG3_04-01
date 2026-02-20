#include "Command.h"
#include "Player.h"

ICommand::~ICommand() {}

void MoveRightCommand::Execute(Player& player) {

	player.MoveRight/*右へ移動*/();
}

void MoveLeftCommand::Execute(Player& player) {

	player.MoveLeft/*左へ移動*/();
}