#pragma once

#include <stddef.h>
#include <stdint.h>

typedef enum {
  NOTE_C,
  NOTE_CS,
  NOTE_D,
  NOTE_DS,
  NOTE_E,
  NOTE_F,
  NOTE_FS,
  NOTE_G,
  NOTE_GS,
  NOTE_A,
  NOTE_AS,
  NOTE_B
} NoteName;

typedef enum {
  WAVE_SINE,
  WAVE_SQUARE,
  WAVE_TRIANGLE,
  WAVE_SAWTOOTH,
  WAVE_NOISE
} WaveType;

typedef enum {
  N_WHOLE,
  N_HALF,
  N_QUARTER,
  N_EIGHT,
  N_SIXTEENTH,
} NoteDuration;

typedef struct {
  uint8_t N;
  uint8_t D;
} TimeSignature;

typedef enum {
  EVENT_NOTE,
  EVENT_CHORD,
  EVENT_PAUSE
} EventType;

typedef struct {
  uint8_t *items;
  size_t count;
  size_t capacity;
} Samples;

typedef struct {
  NoteName name;
  float frequency;
  uint8_t octave;

  NoteDuration duration;
  double amplitude;
} Note;

typedef struct {
  Note* items;
  size_t count;
  size_t capacity;

  uint8_t duration;
} Chord;

typedef struct {
    EventType type;

    union {
        Note note;
        Chord chord;
    };
} TrackEvent;

typedef struct {
  TrackEvent *events;
  size_t count;
  size_t capacity;
} Track;

typedef struct {
  uint16_t channels_nr;
  uint32_t sample_rate;
  uint16_t bpm;
  TimeSignature sig;
} SongInfo;

typedef struct {
  Track* items;
  size_t count;
  size_t capacity;

  SongInfo info;
} Song;

typedef struct {
  char Riff[4]; // 4 bytes; RIFF
  uint32_t ChunkSize; // 4 bytes; "remaining file size in bytes"
  char FormatId[4]; // 4 bytes; WAVE
  char ChunkId[4]; // 4 bytes; "fmt "
  uint32_t Subchunk1Size;
  uint16_t AudioFormat; // 2 bytes; 0x0001 - PCM
  uint16_t NumChannels; // 2 bytes; 1 - mono, 2 - stereo
  uint32_t SampleRate; // 4 bytes; 44100
  uint32_t ByteRate; // 4 bytes; SampleRate * NumChannels * BitsPerSample / 8
  uint16_t BlockAlign; // 2 bytes; NumChannels * BitsPerSample / 8
  uint16_t BitsPerSample; // 2 bytes; 8, 16, 24 for PCM;
  char dataId[4]; // 4 bytes; "data"
  uint32_t Subchunk2Size;
} WavHeader;
