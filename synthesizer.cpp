
#include "synthesizer.h"
#include <cmath>
#include <iostream>
using  namespace std;

VCO::VCO(float sampleRate)
    : phase(0.0f), phaseIncrement(0.0f),
    sampleRate(sampleRate), waveform(0) {
}

float VCO::process() {
    float output = 0.0f;

    switch (waveform) {
    case 0: // Sine
        output = sinf(2.0f * 3.14159f * phase);
        break;
    case 1: // Saw
        output = 2.0f * phase - 1.0f;  
        break;
    case 2: // Square
        output = (phase < 0.5f) ? 1.0f : -1.0f;
        break;
    case 3: // Triangle
        output = (phase < 0.5f) ?
            4.0f * phase - 1.0f :
            3.0f - 4.0f * phase;
        break;
    }

    phase += phaseIncrement;
    if (phase >= 1.0f) phase -= 1.0f;

    return output;
}

void VCO::setFrequency(float freq) {
    phaseIncrement = freq / sampleRate;
}

void VCO::setWaveform(int wave) {
    waveform = wave % 4;
}


Synthesizer::Synthesizer()
    : sampleRate(44100.0f), currentNote(0.0f),
    gate(false), cutoff(1000.0f), resonance(0.7f) {

    oscillators.emplace_back(sampleRate);
    oscillators.emplace_back(sampleRate);     // 2 осциллятора
}

Synthesizer::~Synthesizer() {}

void Synthesizer::initialize() {
   cout << "Synthesizer initialized at " << sampleRate << " Hz" << endl;
}

void Synthesizer::process(float* buffer, int samples) {
    for (int i = 0; i < samples; i++) {
        float sample = 0.0f;

        for (auto& osc : oscillators) {
            sample += osc.process();
        }

        sample *= 0.3f;

        buffer[i] = sample;
    }
}

void Synthesizer::noteOn(int note, float velocity) {
    float freq = 440.0f * powf(2.0f, (note - 69) / 12.0f);

    for (auto& osc : oscillators) {
        osc.setFrequency(freq);
    }

    gate = true;
    currentNote = freq;

    cout << "Note On: " << note << " (" << freq << " Hz)" << endl;
}

void Synthesizer::noteOff() {
    gate = false;
    std::cout << "Note Off" << std::endl;
}

void Synthesizer::setCutoff(float cutoff) {
    this->cutoff = cutoff;
    cout << "Cutoff: " << cutoff << " Hz" << endl;
}

void Synthesizer::setResonance(float resonance) {
    this->resonance = resonance;
    cout << "Resonance: " << resonance << endl;
}