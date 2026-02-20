#include "InputHandler.h"
#include <Novice.h>

ICommand* InputHandler::HandleInput() {

	if (Novice::CheckHitKey(DIK_A)) {
		return pressKeyA_;/*Aが押された*/
	}

	if (Novice::CheckHitKey(DIK_D)) {
		return pressKeyD_;/*Dが押された*/
	}

	return nullptr;
}

void InputHandler::AssignMoveLeftCommand2PressKeyA/*Aが押されたら左移動の関数（コマンド）をセット*/() {

	ICommand* command = new MoveLeftCommand/*左移動コマンドクラス*/();
	this->pressKeyA_ = command;
}

void InputHandler::AssignMoveRightCommand2PressKeyD/*Dが押されたら右移動の関数（コマンド）をセット*/() {

	ICommand* command = new MoveRightCommand/*右移動コマンドクラス*/();
	this->pressKeyD_ = command;
}