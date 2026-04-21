// Implementation for ACMOJ Problem 2994 - Memo
#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <vector>

#include "event.h"

// Implement the custom notification by delegating to base and appending generator output.
inline std::string CustomNotifyLateEvent::GetNotification(int n) const {
  // 1) Call base implementation (NotifyLateEvent::GetNotification)
  std::string base = NotifyLateEvent::GetNotification(n);
  // 2) Call generator to produce personalized text
  std::string extra = generator_ ? generator_(n) : std::string();
  // 3) Concatenate
  return base + extra;
}

class Memo {
 public:
  Memo() = delete;

  // Simulate hours 1..duration inclusive.
  explicit Memo(int duration) : duration_(duration), current_(0) {
    if (duration_ < 0) duration_ = 0;
  }

  ~Memo() = default;  // does not own events

  // Add an event pointer (not owned).
  void AddEvent(const Event* event) {
    if (event) events_.push_back(event);
  }

  // Advance one hour and emit notifications for this hour.
  void Tick() {
    if (current_ >= duration_) return;  // nothing more to simulate
    ++current_;

    for (const Event* e : events_) {
      if (!e || e->IsComplete()) continue;

      int dl = e->GetDeadline();

      // NormalEvent: notify exactly at deadline (n == 0)
      if (auto ne = dynamic_cast<const NormalEvent*>(e)) {
        (void)ne;
        if (current_ == dl) {
          std::cout << e->GetNotification(0) << '\n';
        }
        continue;
      }

      // NotifyBeforeEvent: pre-remind at (deadline - notify_time + 1), and again at deadline
      if (auto nb = dynamic_cast<const NotifyBeforeEvent*>(e)) {
        int pre_t = dl - nb->GetNotifyTime() + 1;
        if (current_ == pre_t) {
          std::cout << e->GetNotification(0) << '\n';
          continue;
        }
        if (current_ == dl) {
          std::cout << e->GetNotification(1) << '\n';
          continue;
        }
        continue;
      }

      // NotifyLateEvent (and CustomNotifyLateEvent):
      // notify at deadline (n=0), then every frequency hours late (n = delta/freq)
      if (auto nl = dynamic_cast<const NotifyLateEvent*>(e)) {
        if (current_ == dl) {
          std::cout << e->GetNotification(0) << '\n';
          continue;
        }
        if (current_ > dl) {
          int freq = nl->GetFrequency();
          if (freq > 0) {
            int delta = current_ - dl;
            if (delta % freq == 0) {
              int n = delta / freq;  // n >= 1
              std::cout << e->GetNotification(n) << '\n';
            }
          }
        }
        continue;
      }
    }
  }

 private:
  int duration_{0};
  int current_{0};
  std::vector<const Event*> events_{};
};

#endif  // SRC_HPP
