#pragma once

/*******************************************
 * キー入力処理
 ******************************************/
// キー入力状態を初期化する
void KeyInput_Initialize();

// キー入力状態を更新する
void KeyInput_Update();

// キーを押した瞬間を判定する
bool KeyTrigger(int key);

// キーを押している間を判定する
bool KeyPress(int key);

// キーを離した瞬間を判定する
bool KeyRelease(int key);
