#pragma once
#include <GameCommon.hpp>


struct ModeClassicQuiz {
  public:
  static constexpr double max_time_per_quiz = 10;
  static constexpr double review_time = 2.5;

  private:
  int correct_count = 0;
  int failed_count = 0;
  double clock = 0;
  bool in_review = false;
  int selected_answer = -1;
  Quizer* quizer = nullptr;
  Quiz quiz = {};

  public:
  ModeClassicQuiz(Quizer& quizer);

  public:
  auto initialize(State) -> void;
  auto update(State current) -> State;
  auto finalize(State) -> void;

  public:
  auto operator()(Phase phase, State current) -> State;
};

