#include <stdio.h>
#include <stdint.h>
#include <math.h>

#define NOB_IMPLEMENTATION
#include "divan/nob.h"

// PARTS OF DIVAN
#include "divan/types.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Note methods

Note get_note(NoteName name, uint8_t octave, NoteDuration duration, double volume);
int get_note_value(NoteDuration duration);

// Wave methods

Samples generate_sine(SongInfo info, Note note);
Samples generate_square(SongInfo info, Note note);
Samples generate_triangle(SongInfo info, Note note);
Samples generate_sawtooth(SongInfo info, Note note);
Samples generate_noise(SongInfo info, Note note);

float generate_note_wave(Note note, WaveType wave_type);
float generate_chord_wave(Chord chord, WaveType wave_type);


// Track methods

// File methods

WavHeader create_wav_header(Song *song);
FILE* create_wav_file(const char *path);
void write_wav_header(FILE *file, WavHeader *header);
void write_wav_song(FILE *file, Song *song);

#ifdef DIVAN_IMPLEMENTATION

Note get_note(NoteName name, uint8_t octave, NoteDuration duration, double volume) {
  Note note = {.name = name, .octave = octave, .duration = duration, .amplitude = 127.0 * volume / 100.0};
  int midi_note;
  switch (name) {
  case NOTE_C:
    midi_note = 60 + (octave - 4) * 12;
    break;
  case NOTE_CS:
    midi_note = 61 + (octave - 4) * 12;
    break;
  case NOTE_D:
    midi_note = 62 + (octave - 4) * 12;
    break;
  case NOTE_DS:
    midi_note = 63 + (octave - 4) * 12;
    break;
  case NOTE_E:
    midi_note = 64 + (octave - 4) * 12;
    break;
  case NOTE_F:
    midi_note = 65 + (octave - 4) * 12;
    break;
  case NOTE_FS:
    midi_note = 66 + (octave - 4) * 12;
    break;
  case NOTE_G:
    midi_note = 67 + (octave - 4) * 12;
    break;
  case NOTE_GS:
    midi_note = 68 + (octave - 4) * 12;
    break;
  case NOTE_A:
    midi_note = 69 + (octave - 4) * 12;
    break;
  case NOTE_AS:
    midi_note = 70 + (octave - 4) * 12;
    break;
  case NOTE_B:
    midi_note = 71 + (octave - 4) * 12;
    break;
  }
  note.frequency = 440.0 * pow(2.0, (midi_note - 69) / 12.0);
  return note;
}

Samples generate_sine(SongInfo info, Note note) {
  Samples samples = {0};
  int x = get_note_value(note.duration);

  double secs = (60.0/info.bpm) * ( (double) info.sig.D / x);
  size_t total_samples = secs * info.sample_rate;

  for (size_t i = 0; i < total_samples; i++) {
    double time = (double)i / info.sample_rate;
    da_append(&samples, (uint8_t)(128.0 + note.amplitude * sin(2.0 * M_PI * note.frequency * time)));
  }
  return samples;
}

Samples generate_square(SongInfo info, Note note) {
  Samples samples = {0};
  int x = get_note_value(note.duration);

  double secs = (60.0/info.bpm) * ( (double) info.sig.D / x);
  size_t total_samples = (size_t) secs * info.sample_rate;

  for (size_t i = 0; i < total_samples; i++) {
    double time = (double)i / info.sample_rate;
    double wave = sin(2.0 * M_PI * note.frequency * time);
    uint8_t sample = wave >= 0.0
      ? 128 + note.amplitude
      : 128 - note.amplitude;
    da_append(&samples, sample);
  }
  return samples;
}

Samples generate_triangle(SongInfo info, Note note) {
  Samples samples = {0};
  int x = get_note_value(note.duration);

  double secs = (60.0/info.bpm) * ( (double) info.sig.D / x);
  size_t total_samples = (size_t) secs * info.sample_rate;

  for (size_t i = 0; i < total_samples; i++) {
    double time = (double)i / info.sample_rate;
    uint8_t sample = (uint8_t)(128.0 + note.amplitude * asin(sin(2.0 * M_PI * note.frequency * time)));
    da_append(&samples, sample);
  }
  return samples;
}

Samples generate_sawtooth(SongInfo info, Note note) {
  Samples samples = {0};
  int x = get_note_value(note.duration);

  uint8_t increment = note.amplitude * note.frequency / 1000;

  double secs = (60.0/info.bpm) * ( (double) info.sig.D / x);
  size_t total_samples = (size_t) secs * info.sample_rate;

  for (size_t i = 0; i < total_samples; i++) {
    double time = (double)i / info.sample_rate;
    uint8_t sample = (uint8_t)(128.0 + note.amplitude * asin(sin(2.0 * M_PI * note.frequency * time)));
    da_append(&samples, sample);
  }
  return samples;
}

Samples generate_noise(SongInfo info, Note note);

int get_note_value(NoteDuration duration) {
  switch (duration) {
    case N_WHOLE:
      return 1;
    case N_HALF:
      return 2;
    case N_QUARTER:
      return 4;
    case N_EIGHT:
      return 8;
    case N_SIXTEENTH:
      return 16;
  }
}

void write_note(FILE* f, float note, float volume, float secs) {
  size_t total_samples = secs * 44100;
  double amplitude = 127.0 * volume / 100.0;

  for (size_t i = 0; i < total_samples; i++) {
    double time = (double)i / 44100;
    uint8_t sample = (uint8_t)(128.0 + amplitude * sin(2.0 * M_PI * note * time));

    fwrite(&sample, sizeof(uint8_t), 1, f);
  }
}

void write_chord(FILE *f, size_t count, float notes[], float volume, float secs) {
  size_t total_samples = secs * 44100;
  double amplitude = 127.0 * volume / 100.0;

    for (size_t i = 0; i < total_samples; i++) {
      double time = (double)i / 44100;

      double sample_sum = 0.0;

      for (size_t n = 0; n < count; ++n) {
        sample_sum += sin(2.0 * M_PI * notes[n] * time);
      }

      sample_sum /= count;

      uint8_t sample = (uint8_t)(128.0 + amplitude * sample_sum);

      fwrite(&sample, sizeof(uint8_t), 1, f);
  }
}

WavHeader create_wav_header(Song *song) {
  WavHeader header = {0};

  memcpy(header.Riff, "RIFF", 4);
  header.ChunkSize = (uint32_t) song->count + 36;
  memcpy(header.FormatId, "WAVE", 4);
  memcpy(header.ChunkId, "fmt ", 4);
  header.Subchunk1Size = (uint32_t) 16;
  header.AudioFormat = (uint16_t) 1;
  header.NumChannels = song->info.channels_nr;
  header.SampleRate = song->info.sample_rate;
  header.ByteRate = (uint32_t) song->info.sample_rate * song->info.channels_nr;
  header.BlockAlign = (uint16_t) song->info.channels_nr;
  header.BitsPerSample = (uint16_t) 8;
  memcpy(header.dataId, "data", 4);
  header.Subchunk2Size = song->count;

  return header;
}

void write_wav_header(FILE *file, WavHeader *header) {
  fwrite(&header->Riff,          4, 1, file);
  fwrite(&header->ChunkSize,     4, 1, file);
  fwrite(&header->FormatId,      4, 1, file);
  fwrite(&header->ChunkId,       4, 1, file);
  fwrite(&header->Subchunk1Size, 4, 1, file);
  fwrite(&header->AudioFormat,   2, 1, file);
  fwrite(&header->NumChannels,   2, 1, file);
  fwrite(&header->SampleRate,    4, 1, file);
  fwrite(&header->ByteRate,      4, 1, file);
  fwrite(&header->BlockAlign,    2, 1, file);
  fwrite(&header->BitsPerSample, 2, 1, file);
  fwrite(&header->dataId,        4, 1, file);
  fwrite(&header->Subchunk2Size, 4, 1, file);
}

#endif // DIVAN_IMPLEMENTATION
