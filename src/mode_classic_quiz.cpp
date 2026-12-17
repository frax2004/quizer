#include <ModeClassicQuiz.hpp>

using namespace string_literals;
using namespace std;


ModeClassicQuiz::ModeClassicQuiz(Quizer& quizer) {
  this->quizer = &quizer;
  quiz = quizer.random_quiz();
}

auto ModeClassicQuiz::initialize(State) -> void {
  PlayMusicStream(QUIZ_MUSIC);
  QUIZ_MUSIC.looping = true;
}

auto ModeClassicQuiz::update(State current) -> State {
  Vector2 window = { (float)GetRenderWidth(), (float)GetRenderHeight() };

  BeginDrawing();
  ClearBackground(Color{70, 23, 143, 255});

  Vector2 mouse = GetMousePosition();

  int total_answers = correct_count + failed_count;
  float accuracy = (total_answers > 0) ? ((float)correct_count / (float)total_answers) * 100.0f : 0.0f;

  DrawRectangle(0, 0, (int)window.x, 60, Color{50, 15, 105, 255});

  DrawRectangleRounded(Rectangle{30, 12, 140, 36}, 0.3f, 6, Color{38, 137, 12, 255});
  DrawTextEx(ARIAL, format("Corrette: {}", correct_count).c_str(), Vector2{42, 20}, 20.0f, 1.0f, WHITE);

  DrawRectangleRounded(Rectangle{185, 12, 130, 36}, 0.3f, 6, Color{226, 27, 60, 255});
  DrawTextEx(ARIAL, format("Sbagliate: {}", failed_count).c_str(), Vector2{200, 20}, 20.0f, 1.0f, WHITE);

  DrawRectangleRounded(Rectangle{330, 12, 180, 36}, 0.3f, 6, ColorLerp(Color{226, 27, 60, 255}, Color{38, 137, 12, 255}, accuracy/100.f));
  DrawTextEx(ARIAL, format("Precisione: {:.1f}%", accuracy).c_str(), Vector2{345, 20}, 20.0f, 1.0f, WHITE);

  Rectangle question_box = { 50, 80, window.x - 100, 180 };
  DrawRectangleRounded(question_box, 0.08f, 8, WHITE);
  DrawRectangleRoundedLines(question_box, 0.08f, 8, Color{210, 210, 210, 255});

  float prompt_font_size = 32.0f;
  Vector2 prompt_dim = MeasureTextEx(ARIAL, quiz.question.c_str(), prompt_font_size, 1.5f);
  Vector2 prompt_pos = {
    question_box.x + (question_box.width - prompt_dim.x) / 2.0f,
    question_box.y + (question_box.height - prompt_dim.y) / 2.0f
  };
  DrawTextEx(ARIAL, quiz.question.c_str(), prompt_pos, prompt_font_size, 1.5f, Color{30, 30, 30, 255});

  float grid_x = 50.0f;
  float grid_y = 280.0f;
  float gap = 20.0f;
  float tile_w = (window.x - 100.0f - gap) / 2.0f;
  float tile_h = (window.y - 280.0f - 70.0f - gap) / 2.0f;

  Rectangle tiles[4] = {
    { grid_x, grid_y, tile_w, tile_h },
    { grid_x + tile_w + gap, grid_y, tile_w, tile_h },
    { grid_x, grid_y + tile_h + gap, tile_w, tile_h },
    { grid_x + tile_w + gap, grid_y + tile_h + gap, tile_w, tile_h }
  };

  Color base_colors[4] = {
    Color{ 226, 27, 60, 255 },
    Color{ 19, 104, 206, 255 },
    Color{ 216, 158, 0, 255 },
    Color{ 38, 137, 12, 255 }
  };

  Color hover_colors[4] = {
    Color{ 255, 65, 95, 255 },
    Color{ 50, 140, 255, 255 },
    Color{ 255, 190, 20, 255 },
    Color{ 55, 180, 25, 255 }
  };

  if(not in_review and IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    int idx = 0;
    for(auto [truth, answer] : quiz.answers) {
      if(CheckCollisionPointRec(mouse, tiles[idx])) {
        selected_answer = idx;
        in_review = true;
        clock = 0;
        if(truth) {
          ++correct_count;
        } else {
          ++failed_count;
        }
        break;
      }
      ++idx;
    }
  }

  float initial_ans_font_size = 28.0f;
  bool hovering = false;

  for(int i = 0; auto [truth, answer] : quiz.answers) {
    float ans_font_size = initial_ans_font_size;
    float max_w = tiles[i].width - 40.0f;
    Vector2 text_dim = MeasureTextEx(ARIAL, answer.c_str(), ans_font_size, 1.0f);

    if(text_dim.x > max_w) {
      ans_font_size = max(10.0f, ans_font_size * (max_w / text_dim.x));
      text_dim = MeasureTextEx(ARIAL, answer.c_str(), ans_font_size, 1.0f);
    }
    while(text_dim.x > max_w and ans_font_size > 10.0f) {
      ans_font_size -= 1.0f;
      text_dim = MeasureTextEx(ARIAL, answer.c_str(), ans_font_size, 1.0f);
    }

    Vector2 text_pos = {
      tiles[i].x + (tiles[i].width - text_dim.x) / 2.0f,
      tiles[i].y + (tiles[i].height - text_dim.y) / 2.0f
    };

    if(in_review) {
      bool is_correct = truth;
      bool is_selected_failed = (i == selected_answer and not truth);

      if(is_correct or is_selected_failed) {
        Color draw_color = is_correct ? Color{ 38, 137, 12, 255 } : Color{ 226, 27, 60, 255 };
        DrawRectangleRounded(tiles[i], 0.08f, 8, draw_color);
        DrawTextEx(ARIAL, answer.c_str(), text_pos, ans_font_size, 1.0f, WHITE);
      }
    } else {
      bool is_hovered = CheckCollisionPointRec(mouse, tiles[i]);
      hovering |= is_hovered;
      Color draw_color = is_hovered ? hover_colors[i] : base_colors[i];
      DrawRectangleRounded(tiles[i], 0.08f, 8, draw_color);
      DrawTextEx(ARIAL, answer.c_str(), text_pos, ans_font_size, 1.0f, WHITE);
    }
    ++i;
  }

  SetMouseCursor((not in_review and hovering) ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_ARROW);

  double current_max_time = in_review ? review_time : max_time_per_quiz;
  float coefficient = clamp(1.0f - (float)(clock / current_max_time), 0.0f, 1.0f);

  DrawRectangle(0, (int)(window.y - 50.0f), (int)window.x, 50, Color{50, 15, 105, 255});
  DrawRectangle(0, (int)(window.y - 50.0f), (int)(window.x * coefficient), 50, ColorLerp(RED, GREEN, coefficient));

  EndDrawing();

  if(in_review) {
    if(review_time - clock < numeric_limits<double>::epsilon()) {
      clock = 0;
      in_review = false;
      selected_answer = -1;
      quiz = quizer->random_quiz();
    } else {
      clock += GetFrameTime();
    }
  } else {
    if(max_time_per_quiz - clock < numeric_limits<double>::epsilon()) {
      ++failed_count;
      clock = 0;
      in_review = true;
      selected_answer = -1;
    } else {
      UpdateMusicStream(QUIZ_MUSIC);
      clock += GetFrameTime();
    }
  }

  return current;
}

auto ModeClassicQuiz::finalize(State) -> void {
  QUIZ_MUSIC.looping = false;
  StopMusicStream(QUIZ_MUSIC);
}

auto ModeClassicQuiz::operator()(Phase phase, State current) -> State {
  switch(phase) {
    case Phase::INITIALIZE: return this->initialize(current), current;
    case Phase::UPDATE: return this->update(current);
    case Phase::FINALIZE: return this->finalize(current), current;
    default: unreachable();
  }
}
