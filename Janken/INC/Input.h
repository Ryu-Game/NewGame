#pragma once
// キー入力初期化
void KeyInput_Initialize();
// キー入力更新
void KeyInput_Update();
// キーが押された瞬間
bool KeyTrigger(int key);
// キーが押されている間
bool KeyPress(int key);
// キーが離された瞬間
bool KeyRelease(int key);
