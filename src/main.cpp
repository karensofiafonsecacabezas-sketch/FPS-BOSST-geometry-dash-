#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <deque>

using namespace geode::prelude;

struct Queued {
    bool down; int button; bool p1; double target;
};

class $modify(CFPlayLayer, PlayLayer) {
    std::deque<Queued> m_q;
    double m_tick = 0.0, m_acc = 0.0;
    double m_pressTick = -1.0;

    static void onModify(auto& self) {
        (void)self.setHookPriorityPre("PlayLayer::handleButton", 5000);
        (void)self.setHookPriorityPre("PlayLayer::update", 5000);
    }

    bool cfgOn() { return Mod::get()->getSettingValue<bool>("enabled"); }
    double lagT() { return (double)Mod::get()->getSettingValue<int>("lag-ticks"); }
    double holdT() { return (double)Mod::get()->getSettingValue<int>("min-hold"); }

    void handleButton(bool down, int button, bool isPlayer1) override {
        if (!cfgOn() || m_isPaused) {
            return PlayLayer::handleButton(down, button, isPlayer1);
        }

        if (down) {
            double target = std::max(0.0, m_tick - lagT());
            m_q.push_back({ true, button, isPlayer1, target });
            m_pressTick = target;

            if (Mod::get()->getSettingValue<bool>("debug")) {
                double err = m_tick - std::round(m_tick);
                Notification::create(fmt::format("error: {:.1f} ms",
                    err * 4.1667), NotificationIcon::Info, 0.5f)->show();
            }
        } else {
            double target = m_tick - lagT();
            double minRel = (m_pressTick >= 0.0) ? m_pressTick + holdT() : target;
            m_q.push_back({ false, button, isPlayer1, std::max(target, minRel) });
            m_pressTick = -1.0;
        }
    }

    void update(float dt) override {
        m_acc += (double)dt * 240.0;
        while (m_acc >= 1.0) {
            m_acc -= 1.0;
            m_tick += 1.0;
            while (!m_q.empty() && m_q.front().target <= m_tick) {
                auto e = m_q.front(); m_q.pop_front();
                PlayLayer::handleButton(e.down, e.button, e.p1);
            }
        }
        PlayLayer::update(dt);
    }

    void resetLevel() override {
        m_q.clear(); m_acc = 0.0; m_tick = 0.0; m_pressTick = -1.0;
        PlayLayer::resetLevel();
    }

    void pauseGame(bool p) override {
        if (p) { m_q.clear(); m_pressTick = -1.0; }
        PlayLayer::pauseGame(p);
    }
};