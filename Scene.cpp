#include "Scene.h"

void Scene::Initialize() {

	inputHandler_ = new InputHandler/*インプットハンドラークラス*/();

	inputHandler_->AssignMoveLeftCommand2PressKeyA/*Aが押されたら左移動の関数（コマンド）をセット*/();
	inputHandler_->AssignMoveRightCommand2PressKeyD/*Dが押されたら右移動の関数（コマンド）をセット*/();

	player_ = new Player();
	player_->Initialize();
}

void Scene::Update() {

	iCommand_ = inputHandler_->HandleInput/*インプットハンドラークラスからAorDに入力チェック*/();

	if (iCommand_) {
		iCommand_->Execute(*player_);
	}

	player_->Update();
}

void Scene::Draw() {

	player_->Draw();
}