
#pragma once
#include <vector>
#include <memory>

class VCO {
public:
    VCO(float sampleRate = 44100.0f);
    float process();
    void setFrequency(float freq);
    void setWaveform(int wave);

private:
    float phase;
    float phaseIncrement;
    float sampleRate;
    int waveform;
};

class Synthesizer {
public:
    Synthesizer();
    ~Synthesizer();

    void initialize();
    void process(float* buffer, int samples);

    void noteOn(int note, float velocity = 1.0f);
    void noteOff();
    void setCutoff(float cutoff); // фигня для управления
    void setResonance(float resonance);

private:
    std::vector<VCO> oscillators;
    float sampleRate;
    float currentNote;
    bool gate;

    float cutoff;
    float resonance;
};