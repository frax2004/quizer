#pragma once
#include <GameCommon.hpp>


struct Menu {
  private:
  AnimationWorld animations { };

  public:
  Menu();

  public:
  auto initialize(State) -> void;
  auto update(State current) -> State;
  auto finalize(State) -> void;

  public:
  auto operator()(Phase phase, State current) -> State;
};

