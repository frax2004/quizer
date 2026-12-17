#pragma once
#include <Random.hpp>
#include <AnimationWorld.hpp>
#include <Quizer.hpp>


enum class Phase {
  INITIALIZE,
  UPDATE,
  FINALIZE,
};

enum class State {
  NONE,
  MENU,
  SETTINGS,
  MODE_CLASSIC_QUIZ,
};

extern Font ARIAL;
extern Music QUIZ_MUSIC;
extern Music MENU_MUSIC;
extern Texture MENU_BG;
extern Texture TITLE;
