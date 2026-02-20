#include <Novice.h>
#include "Scene.h"
#include <stdio.h>
#include <thread>

const char kWindowTitle[] = "LE2D_01_アイダ_ユウカ";

int map[3][10];
void LoadMap()
{
	FILE* fp;

	errno_t err = fopen_s(&fp, "map.csv", "r");
	if (err != 0 || fp == NULL) {
		printf("ファイルを開けませんでした。\n");
	}
	else
	{
		for (int y = 0; y < 3; y++) {
			for (int x = 0; x < 10; x++) {
				if (fscanf_s(fp, "%d,", &map[y][x]) != 1) {
					printf("読めない\n");
				}
			}
		}

		fclose(fp);
	}
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	Scene* scene = new Scene();
	scene->Initialize();

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	// マルチスレッドではある
	std::thread t1(LoadMap);
	/*スレッドt1開始*/;
	t1.join();

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		/// ↓更新処理ここから

		scene->Update();
		
		/// ↑更新処理ここまで

		/// ↓描画処理ここから

		scene->Draw();
		
		for (int y = 0; y < 3; y++)
		{
			for (int x = 0; x < 10; x++)
			{
				if (map[y][x] == 1)
				{
					Novice::DrawBox(x * 100, y * 100, 100, 100, 0.0f, WHITE, kFillModeSolid);
				}
			}
		}
		

		/// ↑描画処理ここまで

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}