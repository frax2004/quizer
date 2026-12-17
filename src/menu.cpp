#include <Menu.hpp>

auto Menu::initialize(State) -> void {
  PlayMusicStream(MENU_MUSIC);
  MENU_MUSIC.looping = true;

  this->animations.playAll();
}

Menu::Menu() {
  this->animations.add("press-start-alpha", Animation{{
    Keyframe{.from = 0.25, .to = 1, .seconds = .5},
    Keyframe{.from = 1, .to = 1, .seconds = .5},
    Keyframe{.from = 1, .to = .25, .seconds = .25},
  }});

  this->animations.get("press-start-alpha").set_loop_enabled(true);
}

auto Menu::update(State current) -> State {
  Rectangle window = {
    0, 0, (float)GetRenderWidth(), (float)GetRenderHeight()
  };

  UpdateMusicStream(MENU_MUSIC);
  BeginDrawing();
  DrawTexturePro(MENU_BG, {0, 0, (float)MENU_BG.width, (float)MENU_BG.height}, window, {0, 0}, 0, WHITE);
  DrawTexturePro(TITLE, {0, 0, (float)TITLE.width, (float)TITLE.height}, window, {0, 0}, 0, WHITE);
  Vector2 text_size = MeasureTextEx(ARIAL, "Premi INVIO per Iniziare", 30, 1);
  DrawTextPro(
    ARIAL, "Premi INVIO per Iniziare", 
    {.5*(window.width - text_size.x), .75*window.height - .5*text_size.y}, 
    {0, 0}, 0, 30, 1, 
    ColorAlpha(WHITE, this->animations.get("press-start-alpha").value())
  );
  EndDrawing();

  this->animations.step(GetFrameTime());

  return IsKeyPressed(KeyboardKey::KEY_ENTER) ? State::MODE_CLASSIC_QUIZ : current;
}

auto Menu::finalize(State) -> void {
  MENU_MUSIC.looping = false;
  PauseMusicStream(MENU_MUSIC);
}

auto Menu::operator()(Phase phase, State current) -> State {
  switch(phase) {
    case Phase::INITIALIZE: return this->initialize(current), current;
    case Phase::UPDATE: return this->update(current);
    case Phase::FINALIZE: return this->finalize(current), current;
    default: unreachable();
  }
}

