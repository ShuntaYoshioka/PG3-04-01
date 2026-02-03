#pragma once
#include "IScene.h"

struct Bullet {
	int x, y;
	bool isShot;
};

struct Enemy {
	int x, y;
	bool isAlive;
};

class StageScene : public IScene {

public:

	void Initialize() override;
	void Update(char* keys, char* preKeys) override;
	void Draw() override;


private:

	int playerPosX_;
	int playerPosY_;

	static const int kMaxBullet = 10;

	Bullet bullets_[kMaxBullet];
	Enemy enemy_;
};