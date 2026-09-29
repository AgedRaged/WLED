#pragma once
#include "wled.h"

#ifndef USERMOD_ID_STAIRLIGHT_PI
#define USERMOD_ID_STAIRLIGHT_PI 59
#endif

class UsermodStairLightPi : public Usermod {
  private:
    // --- Configuration parameters ---
    // Trigger inputs
    int8_t  _topTriggerPin          = -1;
    int8_t  _bottomTriggerPin       = -1;
    int8_t  _topTriggerActiveLevel  = 0;   // 0=LOW, 1=HIGH
    int8_t  _bottomTriggerActiveLevel = 0;
    uint16_t _topTriggerDebounceMs         = 15;
    uint16_t _bottomTriggerDebounceMs      = 15;
    bool    _extendReversePauseTimeOnTopTrigger = true;
    bool    _extendReversePauseTimeOnBtmTrigger = true;
    bool    _topEnablePull          = true;
    bool    _bottomEnablePull       = true;
    // LDR sensor
    int8_t  _ldrPin                 = -1;
    uint16_t _lightLevelThreshold   = 175;
    uint16_t _lightLevelHystUp      = 50;
    uint16_t _lightLevelHystDn      = 50;
    uint8_t  _lightLevelStableBufLen = 30;
    uint8_t  _lightLevelReadoutsPerSecond = 10;
    bool     _ldrInvert              = false;
    // Timing
    uint16_t _pauseBetweenStepsMs = 0;
    uint16_t _reversePauseTimeMS    = 30000;
    uint8_t  _maxInterruptSeries    = 100;
    // Fade timing
    uint16_t _fadeUpTimeMs            = 300;
    uint16_t _fadeDownTimeMs          = 300;
    uint16_t _fadeAmbientOnOffTimeMs           = 800;
    // Brightness levels
    uint8_t  _ambientLightLevel     = 8;
    uint8_t  _fullOnLevel           = 128;
    uint8_t  _lightOffLevel         = 0;

    // --- State machine ---
    enum State : uint8_t {
      ST_INIT,
      ST_IDLE,
      ST_DARK,
      ST_UPWARDS,
      ST_DOWNWARDS,
      ST_TRANSITION
    };
    State _state = ST_INIT;

    // --- Runtime variables ---
    unsigned long _lastLoop         = 0;
    bool          enabled           = true;
    bool          _initDone         = false;
    bool          _wasEnabled       = true;

    // LDR sensor
    unsigned long _lastLdrRead      = 0;
    uint16_t      _ldrReadIntervalMs = 100;
    uint16_t      _ldrBuffer[32]    = {0};
    uint8_t       _ldrBufIdx        = 0;
    uint8_t       _ldrBufCount      = 0;
    uint16_t      _ldrSmoothed      = 0;
    bool          _ldrWasAnimating  = false;
    bool          _isDark           = false;
    bool          _isStable         = false;
    uint8_t       _stableCount      = 0;

    // Trigger — poll-based edge detection + lockout
    bool     _topLastRaw            = false;
    bool     _bottomLastRaw         = false;
    unsigned long _topLastFireTime  = 0;
    unsigned long _bottomLastFireTime = 0;
    bool     _topTriggerFired       = false;
    bool     _bottomTriggerFired    = false;



    // Segments
    uint8_t  _numSteps              = 0;
    uint16_t _stepStart[32]         = {0};
    uint16_t _stepEnd[32]           = {0};
    uint8_t  _lastSegCount          = 0;

    // State machine timing
    unsigned long _stateStart       = 0;
    int8_t        _currentStep      = -1;
    uint8_t       _interruptCount   = 0;
    unsigned long _stepStartTime    = 0;
    unsigned long _allLitTime       = 0;

    // Fade control
    uint8_t  _fadeBrightness[32]    = {0};
    uint8_t  _fadeTarget[32]        = {0};
    uint8_t  _fadeFrom[32]          = {0};
    unsigned long _fadeStart[32]    = {0};

    static const char _name[];
    static const char _enabled[];

#ifdef WLED_DEBUG
    State  _debugPrevState         = ST_INIT;
    bool   _debugLoopPrevEnabled   = true;
    bool   _debugLoopPrevDark      = false;
    bool   _debugLoopPrevStable    = false;
    bool   _debugLoopPrevTopFired  = false;
    bool   _debugLoopPrevBotFired  = false;
    unsigned long _debugLastDump   = 0;
    unsigned long _debugLoopCount  = 0;
    bool   _debugTopWasActive      = false;
    bool   _debugBotWasActive      = false;
    bool   _debugPrintedTriggerIgnored = false;
#endif

    bool isTriggerActive(bool rawLevel, bool activeLevelHigh) {
      return activeLevelHigh ? rawLevel : !rawLevel;
    }

    uint8_t triggerPinMode(int8_t activeLevel, bool usePull) {
      if (!usePull) return INPUT;
      return activeLevel == 1 ? INPUT_PULLDOWN : INPUT_PULLUP;
    }

    int triggerEdge(int8_t activeLevel) {
      return activeLevel == 1 ? RISING : FALLING;
    }

    uint16_t scaleBrightness(uint8_t level) {
      return (uint16_t(level) * strip.getBrightness()) / 255;
    }

    uint32_t makeColor(uint8_t brightness) {
      uint32_t col;
      if (strip.getSegmentsNum() > 0) {
        col = strip.getSegment(0).colors[0];
        uint8_t w = (col >> 24) & 0xFF;
        uint8_t r = (col >> 16) & 0xFF;
        uint8_t g = (col >> 8) & 0xFF;
        uint8_t b = col & 0xFF;
        w = (uint16_t(w) * brightness) / 255;
        r = (uint16_t(r) * brightness) / 255;
        g = (uint16_t(g) * brightness) / 255;
        b = (uint16_t(b) * brightness) / 255;
        col = RGBW32(r, g, b, w);
      } else {
        col = RGBW32(0, 0, 0, brightness);
      }
      if (gammaCorrectCol) col = gamma32inv(col);
      return col;
    }

    void writeStepPixels(uint8_t step, uint32_t color) {
      if (step >= _numSteps) return;
      for (uint16_t i = _stepStart[step]; i < _stepEnd[step]; i++) {
        strip.setPixelColor(i, color);
      }
    }

    void writeAllPixels(uint32_t color) {
      for (uint16_t i = 0; i < strip.getLengthTotal(); i++) {
        strip.setPixelColor(i, color);
      }
    }

    void writeRangePixels(uint16_t start, uint16_t end, uint32_t color) {
      for (uint16_t i = start; i < end; i++) {
        strip.setPixelColor(i, color);
      }
    }

    void clearAll() {
      writeAllPixels(RGBW32(0, 0, 0, 0));
      strip.show();
    }

    void resetStateMachine() {
      for (uint8_t s = 0; s < 32; s++) {
        _fadeBrightness[s] = 0;
        _fadeTarget[s] = 0;
        _fadeFrom[s] = 0;
        _fadeStart[s] = 0;
      }
      _interruptCount = 0;
      _currentStep = -1;
      _stepStartTime = 0;
      _allLitTime = 0;
      _topTriggerFired = false;
      _bottomTriggerFired = false;
      _state = ST_INIT;
      _stateStart = millis();
    }

    void scanSegments() {
      uint8_t segCount = strip.getSegmentsNum();
      if (segCount == 0) {
        _numSteps = 1;
        _stepStart[0] = 0;
        _stepEnd[0] = strip.getLengthTotal();
      } else {
        if (segCount > 32) segCount = 32;
        _numSteps = segCount;
        for (uint8_t s = 0; s < segCount; s++) {
          Segment &seg = strip.getSegment(s);
          _stepStart[s] = seg.start;
          _stepEnd[s] = seg.stop;
        }
      }
      _lastSegCount = segCount;
    }

    void readLDR() {
      unsigned long now = millis();
      if (now - _lastLdrRead < _ldrReadIntervalMs) return;
      _lastLdrRead = now;

      int raw = analogRead(_ldrPin);
      if (raw < 0) raw = 0;
      if (raw > 4095) raw = 4095;

      _ldrBuffer[_ldrBufIdx] = uint16_t(raw);
      _ldrBufIdx++;
      if (_ldrBufIdx >= sizeof(_ldrBuffer)/sizeof(_ldrBuffer[0])) _ldrBufIdx = 0;
      if (_ldrBufCount < sizeof(_ldrBuffer)/sizeof(_ldrBuffer[0])) _ldrBufCount++;

      uint32_t sum = 0;
      for (uint8_t i = 0; i < _ldrBufCount; i++) sum += _ldrBuffer[i];
      _ldrSmoothed = uint16_t(sum / _ldrBufCount);

      uint16_t effective = _ldrInvert ? (4095 - _ldrSmoothed) : _ldrSmoothed;
      bool wasDark = _isDark;
      if (effective < (_lightLevelThreshold - _lightLevelHystDn)) {
        _isDark = true;
      } else if (effective > (_lightLevelThreshold + _lightLevelHystUp)) {
        _isDark = false;
      }

      if (_isDark == wasDark) {
        _stableCount++;
        if (_stableCount >= _lightLevelStableBufLen) _isStable = true;
      } else {
        _stableCount = 0;
        _isStable = false;
      }

#ifdef WLED_DEBUG
      if (_isDark != _debugLoopPrevDark || _isStable != _debugLoopPrevStable) {
        _debugLoopPrevDark = _isDark;
        _debugLoopPrevStable = _isStable;
        DEBUG_PRINTF("[StairLightPi] LDR: raw=%d smooth=%u thr=%u+%u/-%u dark=%d stable=%d cnt=%u\n",
          raw, _ldrSmoothed, _lightLevelThreshold, _lightLevelHystUp, _lightLevelHystDn,
          _isDark, _isStable, _stableCount);
      }
#endif
    }

    // AI: below section was generated by an AI
    // True while every step fade has reached its target brightness, i.e. the
    // LED output is constant. LDR sampling is only meaningful in this
    // condition: a changing LED output illuminates the sensor and would make
    // the dark/bright decision depend on the animation itself instead of the
    // ambient light. The constant ambient light level in the steady state is
    // part of the threshold/hysteresis calibration.
    bool ledsAtSteadyState() const {
      for (uint8_t s = 0; s < _numSteps; s++) {
        if (_fadeBrightness[s] != _fadeTarget[s]) return false;
      }
      return true;
    }

    // Discards all buffered LDR samples and the stability state. Called after
    // an animation ends so that the dark/bright decision is rebuilt
    // exclusively from fresh readings that are not polluted by the LED's own
    // light. _isDark is intentionally kept: it still describes the ambient
    // light level last measured under valid (non self-illuminated) conditions.
    void resetLdrFilter() {
      _ldrBufIdx = 0;
      _ldrBufCount = 0;
      _ldrSmoothed = 0;
      _stableCount = 0;
      _isStable = false;
    }
    // AI: end

    void updateTriggers() {
      unsigned long now = millis();

      if (_topTriggerPin >= 0) {
        bool raw = digitalRead(_topTriggerPin) == HIGH;
        bool active = isTriggerActive(raw, _topTriggerActiveLevel == 1);
        bool wasActive = isTriggerActive(_topLastRaw, _topTriggerActiveLevel == 1);

        if (active && !wasActive && (now - _topLastFireTime >= _topTriggerDebounceMs)) {
          _topLastFireTime = now;
          _topTriggerFired = true;
#ifdef WLED_DEBUG
          DEBUG_PRINTF("[StairLightPi] Trigger TOP fired @ %lums\n", now);
#endif
        }
        _topLastRaw = raw;
      }

      if (_bottomTriggerPin >= 0) {
        bool raw = digitalRead(_bottomTriggerPin) == HIGH;
        bool active = isTriggerActive(raw, _bottomTriggerActiveLevel == 1);
        bool wasActive = isTriggerActive(_bottomLastRaw, _bottomTriggerActiveLevel == 1);

        if (active && !wasActive && (now - _bottomLastFireTime >= _bottomTriggerDebounceMs)) {
          _bottomLastFireTime = now;
          _bottomTriggerFired = true;
#ifdef WLED_DEBUG
          DEBUG_PRINTF("[StairLightPi] Trigger BOTTOM fired @ %lums\n", now);
#endif
        }
        _bottomLastRaw = raw;
      }
    }

    void fadeStep(uint8_t step, uint8_t targetBrightness) {
      if (step >= _numSteps) return;
      _fadeFrom[step] = _fadeBrightness[step];
      _fadeTarget[step] = targetBrightness;
      _fadeStart[step] = millis();
    }

    void processFades() {
      unsigned long now = millis();
      for (uint8_t s = 0; s < _numSteps; s++) {
        if (_fadeBrightness[s] == _fadeTarget[s]) continue;
        unsigned long elapsed = now - _fadeStart[s];
        uint16_t fadeDuration;
        if (_fadeFrom[s] == 0 || _fadeTarget[s] == 0) {
          fadeDuration = _fadeAmbientOnOffTimeMs;
        } else {
          fadeDuration = (_fadeTarget[s] > _fadeFrom[s]) ? _fadeUpTimeMs : _fadeDownTimeMs;
        }
        if (elapsed >= fadeDuration) {
          _fadeBrightness[s] = _fadeTarget[s];
        } else {
          int16_t range = int16_t(_fadeTarget[s]) - int16_t(_fadeFrom[s]);
          uint32_t t = (uint32_t(elapsed) << 16) / fadeDuration;
          uint32_t t2 = (t * t) >> 16;
          uint32_t t3 = (t2 * t) >> 16;
          uint32_t ss = 3 * t2 - 2 * t3;
          _fadeBrightness[s] = uint8_t(int16_t(_fadeFrom[s]) + (int32_t(range) * int32_t(ss)) / 65536);
        }
      }
    }

    void processStateMachine() {
      unsigned long now = millis();

#ifdef WLED_DEBUG
      if (_state != _debugPrevState) {
        DEBUG_PRINTF("[StairLightPi] State %d -> %d | step=%d int=%d allLit=%lu\n",
          _debugPrevState, _state, _currentStep, _interruptCount, _allLitTime);
        _debugPrevState = _state;
      }
#endif

      switch (_state) {
        case ST_INIT: {
          for (uint8_t s = 0; s < 32; s++) {
            _fadeBrightness[s] = 0;
            _fadeTarget[s] = 0;
            _fadeFrom[s] = 0;
          }
          _interruptCount = 0;
          _state = ST_IDLE;
          _stateStart = now;
          break;
        }

        case ST_IDLE: {
          // AI: below section was generated by an AI
          // Ignore triggers while it is not dark: flags set here would persist
          // and fire a ghost animation later when ST_DARK is entered.
          // Dark-but-not-yet-stable is kept, so a real trigger at dusk still
          // fires once the LDR reading becomes stable.
          if (!_isDark) {
            _topTriggerFired = false;
            _bottomTriggerFired = false;
          }
          // AI: end
          if (_isDark && _isStable) {
            _state = ST_DARK;
            _stateStart = now;
            for (uint8_t s = 0; s < _numSteps; s++) {
              fadeStep(s, _ambientLightLevel);
            }
          }
#ifdef WLED_DEBUG
          if ((_topTriggerFired || _bottomTriggerFired) && (!_isDark || !_isStable)) {
            if (!_debugPrintedTriggerIgnored) {
              _debugPrintedTriggerIgnored = true;
              DEBUG_PRINTF("[StairLightPi] ST_IDLE: trigger ignored topF=%d botF=%d dark=%d stable=%d\n",
                _topTriggerFired, _bottomTriggerFired, _isDark, _isStable);
            }
          } else {
            _debugPrintedTriggerIgnored = false;
          }
#endif
          break;
        }

        case ST_DARK: {
          processFades();
          if (!_isDark && _isStable) {
            _state = ST_IDLE;
            _stateStart = now;
            for (uint8_t s = 0; s < _numSteps; s++) {
              fadeStep(s, _lightOffLevel);
            }
            break;
          }
          if (_topTriggerFired || _bottomTriggerFired) {
#ifdef WLED_DEBUG
            if (!_isDark || !_isStable) {
              DEBUG_PRINTF("[StairLightPi] ST_DARK: trigger suppressed topF=%d botF=%d dark=%d stable=%d\n",
                _topTriggerFired, _bottomTriggerFired, _isDark, _isStable);
            }
#endif
          }
          if (_topTriggerFired && _isDark && _isStable) {
            _topTriggerFired = false;
            _bottomTriggerFired = false;
            _state = ST_DOWNWARDS;
            _stateStart = now;
            _currentStep = -1;
            _stepStartTime = 0;
            _interruptCount = 0;
            break;
          }
          if (_bottomTriggerFired && _isDark && _isStable) {
            _topTriggerFired = false;
            _bottomTriggerFired = false;
            _state = ST_UPWARDS;
            _stateStart = now;
            _currentStep = -1;
            _stepStartTime = 0;
            _interruptCount = 0;
            break;
          }
          break;
        }

        case ST_UPWARDS: {
          if (_currentStep < 0) {
            _currentStep = 0;
            fadeStep(0, _fullOnLevel);
            _currentStep = 1;
            _stepStartTime = now;
          }
          if (_currentStep < int(_numSteps)) {
            if (now - _stepStartTime >= _pauseBetweenStepsMs) {
              fadeStep(uint8_t(_currentStep), _fullOnLevel);
              _currentStep++;
              _stepStartTime = now;
            }
            processFades();
            if (_bottomTriggerFired || _topTriggerFired) {
              _bottomTriggerFired = false;
              _topTriggerFired = false;
              _interruptCount++;
              if (_interruptCount >= _maxInterruptSeries) {
                _state = ST_IDLE;
                _stateStart = now;
              }
            }
          } else {
            if (_allLitTime == 0) _allLitTime = now;

            if (_bottomTriggerFired && _extendReversePauseTimeOnBtmTrigger) {
              _bottomTriggerFired = false;
              _topTriggerFired = false;
              _interruptCount++;
              if (_interruptCount >= _maxInterruptSeries) {
                _state = ST_IDLE;
                _stateStart = now;
                _allLitTime = 0;
              } else {
                _allLitTime = now;
              }
            } else if (_topTriggerFired && _extendReversePauseTimeOnTopTrigger) {
              _bottomTriggerFired = false;
              _topTriggerFired = false;
              _interruptCount++;
              if (_interruptCount >= _maxInterruptSeries) {
                _state = ST_IDLE;
                _stateStart = now;
                _allLitTime = 0;
              } else {
                _allLitTime = now;
              }
            } else if (_bottomTriggerFired || _topTriggerFired) {
              _bottomTriggerFired = false;
              _topTriggerFired = false;
            }

            if (now - _allLitTime >= _reversePauseTimeMS) {
              _state = ST_TRANSITION;
              _stateStart = now;
              _allLitTime = 0;
              for (uint8_t s = 0; s < _numSteps; s++) {
                fadeStep(s, _ambientLightLevel);
              }
            }
            processFades();
          }
          break;
        }

        case ST_DOWNWARDS: {
          if (_currentStep < 0 && _stepStartTime == 0) {
            _currentStep = int(_numSteps) - 1;
            fadeStep(uint8_t(_currentStep), _fullOnLevel);
            _currentStep--;
            _stepStartTime = now;
          }
          if (_currentStep >= 0) {
            if (now - _stepStartTime >= _pauseBetweenStepsMs) {
              fadeStep(uint8_t(_currentStep), _fullOnLevel);
              _currentStep--;
              _stepStartTime = now;
            }
            processFades();
            if (_topTriggerFired || _bottomTriggerFired) {
              _topTriggerFired = false;
              _bottomTriggerFired = false;
              _interruptCount++;
              if (_interruptCount >= _maxInterruptSeries) {
                _state = ST_IDLE;
                _stateStart = now;
              }
            }
          } else {
            if (_allLitTime == 0) _allLitTime = now;

            if (_topTriggerFired && _extendReversePauseTimeOnTopTrigger) {
              _bottomTriggerFired = false;
              _topTriggerFired = false;
              _interruptCount++;
              if (_interruptCount >= _maxInterruptSeries) {
                _state = ST_IDLE;
                _stateStart = now;
                _allLitTime = 0;
              } else {
                _allLitTime = now;
              }
            } else if (_bottomTriggerFired && _extendReversePauseTimeOnBtmTrigger) {
              _bottomTriggerFired = false;
              _topTriggerFired = false;
              _interruptCount++;
              if (_interruptCount >= _maxInterruptSeries) {
                _state = ST_IDLE;
                _stateStart = now;
                _allLitTime = 0;
              } else {
                _allLitTime = now;
              }
            } else if (_bottomTriggerFired || _topTriggerFired) {
              _bottomTriggerFired = false;
              _topTriggerFired = false;
            }

            if (now - _allLitTime >= _reversePauseTimeMS) {
              _state = ST_TRANSITION;
              _stateStart = now;
              _allLitTime = 0;
              for (uint8_t s = 0; s < _numSteps; s++) {
                fadeStep(s, _ambientLightLevel);
              }
            }
            processFades();
          }
          break;
        }

        case ST_TRANSITION: {
          processFades();
          bool allAtTarget = true;
          for (uint8_t s = 0; s < _numSteps; s++) {
            if (_fadeBrightness[s] != _ambientLightLevel) {
              allAtTarget = false;
              break;
            }
          }
          if (allAtTarget) {
            _state = ST_DARK;
            _stateStart = now;
            _allLitTime = 0;
            _interruptCount = 0;
          }
          break;
        }
      }
    }

  public:
    void setup() override {
      if (_topTriggerPin >= 0) {
        if (PinManager::allocatePin(_topTriggerPin, false, PinOwner::UM_StairLightPi)) {
          pinMode(_topTriggerPin, triggerPinMode(_topTriggerActiveLevel, _topEnablePull));
          _topLastRaw = digitalRead(_topTriggerPin) == HIGH;
          _topLastFireTime = millis();
        } else {
          _topTriggerPin = -1;
        }
      }
      if (_bottomTriggerPin >= 0) {
        if (PinManager::allocatePin(_bottomTriggerPin, false, PinOwner::UM_StairLightPi)) {
          pinMode(_bottomTriggerPin, triggerPinMode(_bottomTriggerActiveLevel, _bottomEnablePull));
          _bottomLastRaw = digitalRead(_bottomTriggerPin) == HIGH;
          _bottomLastFireTime = millis();
        } else {
          _bottomTriggerPin = -1;
        }
      }
      if (PinManager::allocatePin(_ldrPin, false, PinOwner::UM_StairLightPi)) {
        pinMode(_ldrPin, INPUT);
      } else {
        _ldrPin = -1;
      }
      scanSegments();
      _ldrReadIntervalMs = 1000 / _lightLevelReadoutsPerSecond;
      _state = ST_INIT;
      _stateStart = millis();
      _initDone = true;

#ifdef WLED_DEBUG
      DEBUG_PRINTLN(F("[StairLightPi] === Setup ==="));
      DEBUG_PRINTF("[StairLightPi] TopTriggerPin=%d mode=%s activeLevel=%d debounce=%u pull=%d\n",
        _topTriggerPin,
        _topTriggerPin >= 0 ? (_topEnablePull ? (_topTriggerActiveLevel == 1 ? "INPUT_PULLDOWN" : "INPUT_PULLUP") : "INPUT") : "disabled",
        _topTriggerActiveLevel, _topTriggerDebounceMs, _topEnablePull);
      DEBUG_PRINTF("[StairLightPi] BottomTriggerPin=%d mode=%s activeLevel=%d debounce=%u pull=%d\n",
        _bottomTriggerPin,
        _bottomTriggerPin >= 0 ? (_bottomEnablePull ? (_bottomTriggerActiveLevel == 1 ? "INPUT_PULLDOWN" : "INPUT_PULLUP") : "INPUT") : "disabled",
        _bottomTriggerActiveLevel, _bottomTriggerDebounceMs, _bottomEnablePull);
      DEBUG_PRINTF("[StairLightPi] LdrPin=%d threshold=%u hystUp=%u hystDn=%u invert=%d\n",
        _ldrPin, _lightLevelThreshold, _lightLevelHystUp, _lightLevelHystDn, _ldrInvert);
      DEBUG_PRINTF("[StairLightPi] Timing: pauseBetweenSteps=%u reversePause=%u maxInterrupt=%u\n",
        _pauseBetweenStepsMs, _reversePauseTimeMS, _maxInterruptSeries);
      DEBUG_PRINTF("[StairLightPi] Brightness: ambient=%u fullOn=%u off=%u\n",
        _ambientLightLevel, _fullOnLevel, _lightOffLevel);
      DEBUG_PRINTF("[StairLightPi] Segments: numSteps=%u\n", _numSteps);
      if (_topTriggerPin >= 0) {
        int v = digitalRead(_topTriggerPin);
        DEBUG_PRINTF("[StairLightPi] Initial TOP raw=%d (%s) isTriggerActive=%d\n",
          v, v == HIGH ? "HIGH" : "LOW",
          isTriggerActive(v == HIGH, _topTriggerActiveLevel == 1));
      }
      if (_bottomTriggerPin >= 0) {
        int v = digitalRead(_bottomTriggerPin);
        DEBUG_PRINTF("[StairLightPi] Initial BOTTOM raw=%d (%s) isTriggerActive=%d\n",
          v, v == HIGH ? "HIGH" : "LOW",
          isTriggerActive(v == HIGH, _bottomTriggerActiveLevel == 1));
      }
      if (_ldrPin >= 0) {
        DEBUG_PRINTF("[StairLightPi] Initial LDR raw=%d\n", analogRead(_ldrPin));
      }
      DEBUG_PRINTLN(F("[StairLightPi] === Setup done ==="));
#endif
    }

    void loop() override {
      if (!enabled) {
        _wasEnabled = false;
        return;
      }
      updateTriggers();  // always poll triggers (every loop iteration, ~0.8ms)
      if (strip.isUpdating()) {
#ifdef WLED_DEBUG
        static unsigned long _debugLastSkip = 0;
        unsigned long _nowSkip = millis();
        if (_nowSkip - _debugLastSkip >= 5000) {
          _debugLastSkip = _nowSkip;
          DEBUG_PRINTLN(F("[StairLightPi] SKIP: strip.isUpdating() == true"));
        }
#endif
        return;
      }
      if (!_wasEnabled) {
        resetStateMachine();
        _wasEnabled = true;
      }

      unsigned long now = millis();
      if (now - _lastLoop < 20) return;
      _lastLoop = now;

      uint8_t segCount = strip.getSegmentsNum();
      if (segCount != _lastSegCount) scanSegments();

      // AI: below section was generated by an AI
      // Freeze the LDR while an animation is running and only sample while
      // the LEDs are in a steady state. Without this, the LEDs' own light
      // reaches the LDR during an animation, the mod believes it is bright
      // ("day") and switches the ambient light completely off after the
      // animation ends instead of returning to the dim ambient level. When
      // the animation ends, the sample buffer is flushed so the decision is
      // rebuilt from fresh, non self-illuminated readings only.
      bool ldrAnimating = (_state == ST_UPWARDS || _state == ST_DOWNWARDS || _state == ST_TRANSITION);
      if (ldrAnimating) {
        if (!_ldrWasAnimating) {
          _ldrWasAnimating = true;
          DEBUG_PRINTLN(F("[StairLightPi] LDR sampling frozen (animation active)"));
        }
      } else {
        if (_ldrWasAnimating) {
          _ldrWasAnimating = false;
          resetLdrFilter();
          DEBUG_PRINTF("[StairLightPi] LDR filter flushed after animation (state=%d)\n", _state);
        }
        if (ledsAtSteadyState()) readLDR();
      }
      // AI: end
      processStateMachine();
      processFades();

#ifdef WLED_DEBUG
      _debugLoopCount++;

      // Periodischer Status-Dump alle 10s
      if (now - _debugLastDump >= 10000) {
        _debugLastDump = now;
        bool topRaw = _topTriggerPin >= 0 ? (digitalRead(_topTriggerPin) == HIGH) : false;
        bool botRaw = _bottomTriggerPin >= 0 ? (digitalRead(_bottomTriggerPin) == HIGH) : false;
        bool topAct = isTriggerActive(topRaw, _topTriggerActiveLevel == 1);
        bool botAct = isTriggerActive(botRaw, _bottomTriggerActiveLevel == 1);
        DEBUG_PRINTF("[StairLightPi] DUMP: loops=%lu state=%d en=%d dark=%d stable=%d"
          " top=%s/%d/%lu bot=%s/%d/%lu int=%d step=%d allLit=%lu ldr=%u\n",
          _debugLoopCount, _state, enabled, _isDark, _isStable,
          topRaw ? "HIGH" : "LOW", topAct, now - _topLastFireTime,
          botRaw ? "HIGH" : "LOW", botAct, now - _bottomLastFireTime,
          _interruptCount, _currentStep, _allLitTime ? (now - _allLitTime) : 0, _ldrSmoothed);
        _debugLoopCount = 0;
        _debugTopWasActive = topAct;
        _debugBotWasActive = botAct;
      }

      // Logge wenn Trigger aktiv wird (pin state change)
      if (_topTriggerPin >= 0) {
        bool topRaw = digitalRead(_topTriggerPin) == HIGH;
        bool topAct = isTriggerActive(topRaw, _topTriggerActiveLevel == 1);
        if (topAct && !_debugTopWasActive) {
          _debugTopWasActive = true;
          DEBUG_PRINTF("[StairLightPi] Trigger TOP active: raw=%d lockout=%lums\n",
            topRaw, now - _topLastFireTime);
        } else if (!topAct) {
          _debugTopWasActive = false;
        }
      }
      if (_bottomTriggerPin >= 0) {
        bool botRaw = digitalRead(_bottomTriggerPin) == HIGH;
        bool botAct = isTriggerActive(botRaw, _bottomTriggerActiveLevel == 1);
        if (botAct && !_debugBotWasActive) {
          _debugBotWasActive = true;
          DEBUG_PRINTF("[StairLightPi] Trigger BOTTOM active: raw=%d lockout=%lums\n",
            botRaw, now - _bottomLastFireTime);
        } else if (!botAct) {
          _debugBotWasActive = false;
        }
      }

      if (_state != _debugPrevState || enabled != _debugLoopPrevEnabled ||
          _isDark != _debugLoopPrevDark || _isStable != _debugLoopPrevStable ||
          _topTriggerFired != _debugLoopPrevTopFired || _bottomTriggerFired != _debugLoopPrevBotFired) {
        _debugPrevState = _state;
        _debugLoopPrevEnabled = enabled;
        _debugLoopPrevDark = _isDark;
        _debugLoopPrevStable = _isStable;
        _debugLoopPrevTopFired = _topTriggerFired;
        _debugLoopPrevBotFired = _bottomTriggerFired;
        DEBUG_PRINTF("[StairLightPi] loop: state=%d en=%d topF=%d botF=%d dark=%d stable=%d int=%d\n",
          _state, enabled, _topTriggerFired, _bottomTriggerFired, _isDark, _isStable, _interruptCount);
      }
#endif
    }

    void addToJsonInfo(JsonObject& root) override {
      JsonObject user = root["u"];
      if (user.isNull()) user = root.createNestedObject("u");

      JsonArray infoArr = user.createNestedArray(FPSTR(_name));
      String uiDomString = F("<button class=\"btn btn-xs\" onclick=\"requestJson({");
      uiDomString += FPSTR(_name);
      uiDomString += F(":{");
      uiDomString += FPSTR(_enabled);
      uiDomString += enabled ? F(":false}});\">") : F(":true}});\">");
      uiDomString += F("<i class=\"icons");
      uiDomString += enabled ? F(" on") : F(" off");
      uiDomString += F("\">&#xe08f;</i>");
      uiDomString += F("</button>");
      infoArr.add(uiDomString);

      JsonArray ldrVal = user.createNestedArray(F("LDR Value"));
      ldrVal.add(_ldrSmoothed);

      JsonArray status = user.createNestedArray(F("Light/Dark"));
      status.add(_isDark ? F("Dark") : F("Light"));

      JsonArray stable = user.createNestedArray(F("Stable"));
      stable.add(_isStable ? F("Yes") : F("No"));
    }

    void addToJsonState(JsonObject& root) override {
      JsonObject usermod = root[FPSTR(_name)];
      if (usermod.isNull()) {
        usermod = root.createNestedObject(FPSTR(_name));
      }
      usermod[FPSTR(_enabled)] = enabled;
      usermod[F("InterruptCount")] = _interruptCount;
    }

    void readFromJsonState(JsonObject& root) override {
      JsonObject usermod = root[FPSTR(_name)];
      if (!usermod.isNull()) {
        if (usermod[FPSTR(_enabled)].is<bool>()) {
          enabled = usermod[FPSTR(_enabled)].as<bool>();
        }
        if (usermod[F("InterruptCount")].is<uint8_t>()) {
          _interruptCount = usermod[F("InterruptCount")].as<uint8_t>();
        }
      }
    }

    void addToConfig(JsonObject& root) override {
      JsonObject top = root.createNestedObject(FPSTR(_name));
      top[FPSTR(_enabled)] = enabled;

      JsonObject trigger = top.createNestedObject(F("Trigger"));
      trigger[F("TopTriggerpin")] = _topTriggerPin;
      trigger[F("BottomTriggerpin")] = _bottomTriggerPin;
      trigger[F("TopTriggerActiveLevel")] = _topTriggerActiveLevel;
      trigger[F("BottomTriggerActiveLevel")] = _bottomTriggerActiveLevel;
      trigger[F("TopTriggerDebounceMs")] = _topTriggerDebounceMs;
      trigger[F("BottomTriggerDebounceMs")] = _bottomTriggerDebounceMs;
      trigger[F("ExtendReversePauseTimeOnTopTrigger")] = _extendReversePauseTimeOnTopTrigger;
      trigger[F("ExtendReversePauseTimeOnBtmTrigger")] = _extendReversePauseTimeOnBtmTrigger;
      trigger[F("TopEnablePull")] = _topEnablePull;
      trigger[F("BottomEnablePull")] = _bottomEnablePull;

      JsonObject ldr = top.createNestedObject(F("LDR Sensor"));
      ldr[F("Ldrpin")] = _ldrPin;
      ldr[F("LightLevelThreshold")] = _lightLevelThreshold;
      ldr[F("LightLevelHystUp")] = _lightLevelHystUp;
      ldr[F("LightLevelHystDn")] = _lightLevelHystDn;
      ldr[F("LightLevelStableBufLen")] = _lightLevelStableBufLen;
      ldr[F("LightLevelReadoutsPerSecond")] = _lightLevelReadoutsPerSecond;
      ldr[F("LDRinvert")] = _ldrInvert;

      JsonObject timing = top.createNestedObject(F("Timing"));
      timing[F("PauseBetweenStepsMs")] = _pauseBetweenStepsMs;
      timing[F("ReversePauseTimeMS")] = _reversePauseTimeMS;
      timing[F("MaxInterruptSeries")] = _maxInterruptSeries;
      timing[F("FadeUpTimeMs")] = _fadeUpTimeMs;
      timing[F("FadeDownTimeMs")] = _fadeDownTimeMs;
      timing[F("FadeAmbientOnOffTimeMs")] = _fadeAmbientOnOffTimeMs;

      JsonObject brightness = top.createNestedObject(F("Brightness"));
      brightness[F("AmbientLightLevel")] = _ambientLightLevel;
      brightness[F("FullOnLevel")] = _fullOnLevel;
      brightness[F("LightOffLevel")] = _lightOffLevel;
    }

    bool readFromConfig(JsonObject& root) override {
      JsonObject top = root[FPSTR(_name)];
      bool configComplete = !top.isNull();
      configComplete &= getJsonValue(top[FPSTR(_enabled)], enabled, true);

      int8_t oldTopPin = _topTriggerPin;
      int8_t oldTopActLevel = _topTriggerActiveLevel;
      bool   oldTopPull = _topEnablePull;
      int8_t oldBottomPin = _bottomTriggerPin;
      int8_t oldBotActLevel = _bottomTriggerActiveLevel;
      bool   oldBotPull = _bottomEnablePull;
      int8_t oldLdrPin = _ldrPin;

      JsonObject trigger = top[F("Trigger")];
      configComplete &= !trigger.isNull();
      configComplete &= getJsonValue(trigger[F("TopTriggerpin")], _topTriggerPin, -1);
      configComplete &= getJsonValue(trigger[F("BottomTriggerpin")], _bottomTriggerPin, -1);
      configComplete &= getJsonValue(trigger[F("TopTriggerActiveLevel")], _topTriggerActiveLevel, 0);
      configComplete &= getJsonValue(trigger[F("BottomTriggerActiveLevel")], _bottomTriggerActiveLevel, 0);
      configComplete &= getJsonValue(trigger[F("TopTriggerDebounceMs")], _topTriggerDebounceMs, 15);
      configComplete &= getJsonValue(trigger[F("BottomTriggerDebounceMs")], _bottomTriggerDebounceMs, 15);
      configComplete &= getJsonValue(trigger[F("ExtendReversePauseTimeOnTopTrigger")], _extendReversePauseTimeOnTopTrigger, true);
      configComplete &= getJsonValue(trigger[F("ExtendReversePauseTimeOnBtmTrigger")], _extendReversePauseTimeOnBtmTrigger, true);
      configComplete &= getJsonValue(trigger[F("TopEnablePull")], _topEnablePull, true);
      configComplete &= getJsonValue(trigger[F("BottomEnablePull")], _bottomEnablePull, true);

      JsonObject ldr = top[F("LDR Sensor")];
      configComplete &= !ldr.isNull();
      configComplete &= getJsonValue(ldr[F("Ldrpin")], _ldrPin, -1);
      configComplete &= getJsonValue(ldr[F("LightLevelThreshold")], _lightLevelThreshold, 175);
      _lightLevelThreshold = constrain(_lightLevelThreshold, 0, 4095);
      configComplete &= getJsonValue(ldr[F("LightLevelHystUp")], _lightLevelHystUp, 50);
      _lightLevelHystUp = constrain(_lightLevelHystUp, 0, 4095);
      configComplete &= getJsonValue(ldr[F("LightLevelHystDn")], _lightLevelHystDn, 50);
      _lightLevelHystDn = constrain(_lightLevelHystDn, 0, 4095);
      configComplete &= getJsonValue(ldr[F("LightLevelStableBufLen")], _lightLevelStableBufLen, 30);
      _lightLevelStableBufLen = constrain(_lightLevelStableBufLen, 1, 32);
      configComplete &= getJsonValue(ldr[F("LightLevelReadoutsPerSecond")], _lightLevelReadoutsPerSecond, 10);
      _lightLevelReadoutsPerSecond = constrain(_lightLevelReadoutsPerSecond, 1, 100);
      configComplete &= getJsonValue(ldr[F("LDRinvert")], _ldrInvert, false);

      JsonObject timing = top[F("Timing")];
      configComplete &= !timing.isNull();
      configComplete &= getJsonValue(timing[F("PauseBetweenStepsMs")], _pauseBetweenStepsMs, 0);
      configComplete &= getJsonValue(timing[F("ReversePauseTimeMS")], _reversePauseTimeMS, 30000);
      configComplete &= getJsonValue(timing[F("MaxInterruptSeries")], _maxInterruptSeries, 100);
      configComplete &= getJsonValue(timing[F("FadeUpTimeMs")], _fadeUpTimeMs, 300);
      configComplete &= getJsonValue(timing[F("FadeDownTimeMs")], _fadeDownTimeMs, 300);
      configComplete &= getJsonValue(timing[F("FadeAmbientOnOffTimeMs")], _fadeAmbientOnOffTimeMs, 800);

      JsonObject brightness = top[F("Brightness")];
      configComplete &= !brightness.isNull();
      configComplete &= getJsonValue(brightness[F("AmbientLightLevel")], _ambientLightLevel, 8);
      configComplete &= getJsonValue(brightness[F("FullOnLevel")], _fullOnLevel, 128);
      configComplete &= getJsonValue(brightness[F("LightOffLevel")], _lightOffLevel, 0);

      if (_initDone) {
        if (oldTopPin != _topTriggerPin || oldTopActLevel != _topTriggerActiveLevel || oldTopPull != _topEnablePull) {
          if (oldTopPin >= 0) {
            PinManager::deallocatePin(oldTopPin, PinOwner::UM_StairLightPi);
          }
          if (_topTriggerPin >= 0) {
            if (PinManager::allocatePin(_topTriggerPin, false, PinOwner::UM_StairLightPi)) {
              pinMode(_topTriggerPin, triggerPinMode(_topTriggerActiveLevel, _topEnablePull));
              _topLastRaw = digitalRead(_topTriggerPin) == HIGH;
              _topLastFireTime = millis();
              _topTriggerFired = false;
            } else {
              _topTriggerPin = -1;
            }
          }
        }
        if (oldBottomPin != _bottomTriggerPin || oldBotActLevel != _bottomTriggerActiveLevel || oldBotPull != _bottomEnablePull) {
          if (oldBottomPin >= 0) {
            PinManager::deallocatePin(oldBottomPin, PinOwner::UM_StairLightPi);
          }
          if (_bottomTriggerPin >= 0) {
            if (PinManager::allocatePin(_bottomTriggerPin, false, PinOwner::UM_StairLightPi)) {
              pinMode(_bottomTriggerPin, triggerPinMode(_bottomTriggerActiveLevel, _bottomEnablePull));
              _bottomLastRaw = digitalRead(_bottomTriggerPin) == HIGH;
              _bottomLastFireTime = millis();
              _bottomTriggerFired = false;
            } else {
              _bottomTriggerPin = -1;
            }
          }
        }
        if (oldLdrPin != _ldrPin) {
          if (oldLdrPin >= 0) PinManager::deallocatePin(oldLdrPin, PinOwner::UM_StairLightPi);
          if (_ldrPin >= 0) {
            if (PinManager::allocatePin(_ldrPin, false, PinOwner::UM_StairLightPi)) {
              pinMode(_ldrPin, INPUT);
            } else {
              _ldrPin = -1;
            }
          }
        }
      }

      return configComplete;
    }

    void appendConfigData(Print& uiScript) override {
      uiScript.print(F("ux='StairLightPi';"));
      uiScript.print(F("dd=addDropdown(ux,'Trigger:TopTriggerActiveLevel');"));
      uiScript.print(F("addOption(dd,'LOW',0);"));
      uiScript.print(F("addOption(dd,'HIGH',1);"));
      uiScript.print(F("dd=addDropdown(ux,'Trigger:BottomTriggerActiveLevel');"));
      uiScript.print(F("addOption(dd,'LOW',0);"));
      uiScript.print(F("addOption(dd,'HIGH',1);"));
      uiScript.print(F("dd=addDropdown(ux,'Trigger:TopEnablePull');"));
      uiScript.print(F("addOption(dd,'On',1);"));
      uiScript.print(F("addOption(dd,'Off',0);"));
      uiScript.print(F("dd=addDropdown(ux,'Trigger:BottomEnablePull');"));
      uiScript.print(F("addOption(dd,'On',1);"));
      uiScript.print(F("addOption(dd,'Off',0);"));
      uiScript.print(F("validateConfig=function(){return true;};"));
    }

    void handleOverlayDraw() override {
      if (!enabled) return;
      for (uint8_t s = 0; s < _numSteps; s++) {
        writeStepPixels(s, makeColor(_fadeBrightness[s]));
      }
    }

    uint16_t getId() override {
      return USERMOD_ID_STAIRLIGHT_PI;
    }
  };

const char UsermodStairLightPi::_name[] PROGMEM = "StairLightPi";
const char UsermodStairLightPi::_enabled[] PROGMEM = "enabled";

static UsermodStairLightPi stairlight_pi_usermod;
REGISTER_USERMOD(stairlight_pi_usermod);
