#pragma once


struct Answer {
  string text;
  vector<string> tags;
};

struct Question {
  string prompt = "";
  vector<string> tags = { };
  string pool = "type";
  vector<string> exclude = { };
};

struct Quiz {
  string question = { };
  vector<tuple<bool, string>> answers = { };

  Quiz() = default;
  Quiz(string question, vector<string> truthy, vector<string> falsy);

  auto toString() -> string;
};


struct Quizer {
  private:
  set<string> tags = { };
  vector<Question> questions = { };
  map<string, set<string>> answers_by_tag = { };

  public:
  Quizer(vector<Question> questions, vector<Answer> answers);

  public:
  auto random_quiz() const -> Quiz;
};