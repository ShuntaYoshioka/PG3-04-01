#include "StageScene.h"
#include <Novice.h>

namespace {
	const int kPlayerSpeed = 8;
	const int kBulletSpeed = 12;
	const int kEnemySpeed = 4;
}


void StageScene::Initialize() {
	playerPosX_ = 640;
	playerPosY_ = 650;

	for (int i = 0; i < kMaxBullet; i++) {
		bullets_[i].isShot = false;
	}
	enemy_.isAlive = true;

	enemy_.x = 640;
	enemy_.y = 100;

}

void StageScene::Update(char* keys, char* preKeys) {

	if (keys[DIK_LEFT])  playerPosX_ -= kPlayerSpeed;
	if (keys[DIK_RIGHT]) playerPosX_ += kPlayerSpeed;
	if (preKeys[DIK_SPACE] == 0 && keys[DIK_SPACE] != 0) {
		for (int i = 0; i < kMaxBullet; i++) {
			if (!bullets_[i].isShot) {
				bullets_[i].x = playerPosX_;
				bullets_[i].y = playerPosY_;
				bullets_[i].isShot = true;
				break;
			}
		}
	}

	for (int i = 0; i < kMaxBullet; i++) {
		if (bullets_[i].isShot) {
			bullets_[i].y -= kBulletSpeed;
			if (bullets_[i].y < 0) {
				bullets_[i].isShot = false;
			}
		}
	}


	for (int i = 0; i < kMaxBullet; i++) {
		if (bullets_[i].isShot) {

			if (abs(bullets_[i].x - enemy_.x) < 20 &&
				abs(bullets_[i].y - enemy_.y) < 20) {

				sceneNo = CLEAR; // 当たったら即クリア
			}
		}
	}
}

void StageScene::Draw() {

	Novice::DrawBox(playerPosX_ - 20, playerPosY_ - 20, 40, 40, 0.0f, BLUE, kFillModeSolid);
	
	for (int i = 0; i < kMaxBullet; i++) {
		if (bullets_[i].isShot) {
			Novice::DrawBox(bullets_[i].x - 5, bullets_[i].y - 10, 10, 20, 0.0f, BLUE, kFillModeSolid);
		}
	}

	if (enemy_.isAlive) {
		Novice::DrawEllipse(enemy_.x, enemy_.y, 20, 20, 0.0f, RED, kFillModeSolid);
	}

	Novice::ScreenPrintf(0, 0, "Curernt Scene : Stage");
	Novice::ScreenPrintf(0, 30, "Push Space : Next Scene");
}