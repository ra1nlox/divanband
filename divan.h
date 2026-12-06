#include <ctype.h>
#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <string.h>

#define NOB_IMPLEMENTATION
#include "thirdparty/nob.h"

// PARTS OF DIVAN
#include "include/types.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// DEFINITIONS
// Definitions are sorted from low-level to high-level of abstraction. Preferably use the highest level of abstraction. Using low-level methods can be tricky.

// Note methods

Note get_note(NoteName name, uint8_t octave, NoteDuration duration, double volume);

// Idk how else to pass filename and line number. This crutch works good enough.
Note parse_note_raw(const char* file, int line, const char *note_str, double volume);
Chord parse_chord_raw(const char* file, int line, const char *chord_str, double volume);

#define parse_note(note_str, volume)                    \
  parse_note_raw(__FILE__, __LINE__, note_str, volume)

#define parse_chord(chord_str, volume)                    \
  parse_chord_raw(__FILE__, __LINE__, chord_str, volume)


// Wave methods

Samples generate_pause(SongInfo info, Note pause);
Samples generate_sine(SongInfo info, Note note);
Samples generate_square(SongInfo info, Note note);
Samples generate_triangle(SongInfo info, Note note);
Samples generate_sawtooth(SongInfo info, Note note);
Samples generate_noise(SongInfo info, double amplitude, NoteDuration duration);

// Track methods

void track_add_note(Track *track, const char *str, WaveType type);
void track_add_chord(Track *track, const char *str, WaveType type);
void track_pad_left(Track *track, uint32_t beats);
void track_pad_right(Track *track, uint32_t beats);

// Song methods

void song_add(Song *song, Track track);

// File methods

WavHeader create_wav_header(Song *song);
FILE* create_wav_file(const char *path);
void write_wav_header(FILE *file, WavHeader *header);
void write_wav_song(FILE *file, Song *song);

#ifdef DIVAN_IMPLEMENTATION

// Note methods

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
  case NOTE_P:
    note.frequency = 0;
    note.amplitude = 0;
    return note;
  }

  note.frequency = 440.0 * pow(2.0, (midi_note - 69) / 12.0);
  return note;
}

Note parse_note_raw(const char* file, int line, const char *note_str, double volume) {
  /*
    Little introduction to note notation (and this parser is basically it's interpretter)
    A note string representations is something like 'C4 1/4'
    The first part *before* the space delimiter is the note's name and octave e.g C4 C#3 G5 Ab2
    Note: Do not confuse it with chord notation.
    The second part *after* the space delimiter is the duration. E.g. 1 2 4 8 16
    Note: The '1/' part is presumed.
    TBA: add support for longer notes.

    NOTE: P is a pause. you can't specify an octave, but why would you?
  */

  Note note = {0};
  // TODO: think of something better than returning an empty structure.
  char *error_msg;
  if (strlen(note_str) == 0) {
    error_msg = "Note string is empty";
    goto note_parse_error;
  }

  NoteName name;
  uint8_t octave = 0;
  NoteDuration duration;
  // The offset helps determining if it's a main note or an altered note. If it's altered, then the whole string parsing should be
  int offset = 0;

  // Maybe a huge switch-case is not the best solution... Considering the whole note name is just an enum.
  switch (note_str[0]) {
  case 'C':
    if (note_str[1] == 'b') {
      name = NOTE_B;
      offset += 1;
      // There is only a half step between B and C, so Cb is actually B, but in a different octave.
      octave = -1;
    } else if (note_str[1] == '#') {
      name = NOTE_CS;
      offset += 1;
    } else {
      name = NOTE_C;
    }
    break;

  case 'D':
    if (note_str[1] == 'b') {
      name = NOTE_CS;
      offset += 1;
    } else if (note_str[1] == '#') {
      name = NOTE_DS;
      offset += 1;
    } else {
      name = NOTE_D;
    }
    break;

  case 'E':
    if (note_str[1] == 'b') {
      name = NOTE_DS;
      offset += 1;
    } else if (note_str[1] == '#') {
      name = NOTE_F;
      offset += 1;
    } else {
      name = NOTE_E;
    }
    break;

  case 'F':
    if (note_str[1] == 'b') {
      name = NOTE_E;
      offset += 1;
    } else if (note_str[1] == '#') {
      name = NOTE_FS;
      offset += 1;
    } else {
      name = NOTE_F;
    }
    break;

  case 'G':
    if (note_str[1] == 'b') {
      name = NOTE_FS;
      offset += 1;
    } else if (note_str[1] == '#') {
      name = NOTE_GS;
      offset += 1;
    } else {
      name = NOTE_G;
    }
    break;

  case 'A':
    if (note_str[1] == 'b') {
      name = NOTE_GS;
      offset += 1;
    } else if (note_str[1] == '#') {
      name = NOTE_AS;
      offset += 1;
    } else {
      name = NOTE_A;
    }
    break;

  case 'B':
    if (note_str[1] == 'b') {
      name = NOTE_AS;
      offset += 1;
    } else if (note_str[1] == '#') {
      name = NOTE_C;
      offset += 1;
      // There is only a half step between B and C, so B# is actually C, but in a different octave.
      octave = 1;
    } else {
      name = NOTE_B;
    }
    break;

  case 'P':
    name = NOTE_P;
    offset += 1;
    break;

  default:
    error_msg = "Invalid note";
    goto note_parse_error;
  }

  // We add-assign because of the initial octave offset. If there is no offset then it is equivalent with octave = ...
  if (!isdigit(note_str[offset + 1])) {
    error_msg = "Invalid octave";
    goto note_parse_error;
  }
  if (name == NOTE_P) {
    octave = 0;
  } else {
    octave += atoi(&note_str[offset + 1]); // if the offset is 0, then the octave number will be second, if it's 1, then octave will be 2
  }

  // Check if there is a space
  if (note_str[offset+2] != ' ') {
    duration = 4;
  } else {
    if (!isdigit(note_str[offset + 3])) {
      error_msg = "Invalid note duration";
      goto note_parse_error;
    } else {
      duration = atoi(&note_str[offset + 3]);
      if (duration != 1 && duration != 2 && duration != 4 && duration != 8 &&
          duration != 16) {
        error_msg = "Invalid note duration. Must be 1, 2, 4, 8 or 16";
        goto note_parse_error;
      }
    }
  }

  if (name == NOTE_P) {
    duration = atoi(&note_str[2]);
    if (duration != 1 && duration != 2 && duration != 4 && duration != 8 &&
        duration != 16) {
      error_msg = "Invalid note duration. Must be 1, 2, 4, 8 or 16";
      goto note_parse_error;
    }
  }

  note = get_note(name, octave, duration, volume);

  nob_log(NOB_INFO, "NOTE: %s", note_str);
  nob_log(NOB_INFO, "NOTE: name = %d, freq = %f, octave = %d, dur = %d, amplitude = %f", note.name, note.frequency, note.octave, note.duration, note.amplitude);

  return note;

note_parse_error:
  nob_log(NOB_ERROR, "There is something wrong with the note string in: %s:%d at: %s", file, line, error_msg);
  return note;
}

Chord parse_chord_raw(const char* file, int line, const char *chord_str, double volume) {
  /*
    Little introduction to chord notation (and this parser is basically it's interpretter)
    A chord string representations is something like 'C', 'Cm', 'A7', 'Bbm', 'G5', 'Em', 'Cmaj7', etc.
    First character (or two) is always the root note.
    If nothing else is specified then it is the major triad.
    Then go the specifiers: m, 5, aug, dim,
    Then go additional specifiers 7, m7, maj7, sus2, sus4, add9, add11, add13

    NEW PLAN: just list notes. Parsing chord expressions is exhausting.
    Chord string is just a list of notes now: "C4|E4|G4" is C major, and so on. This way the user gains more control.
    You can also specify now duration of every note separately: "C4 2|E4 4|G4 8" is a valid chord representation.
  */

  Chord chord = {0};
  // TODO: think of something better than returning an empty structure.
  char *error_msg;
  if (strlen(chord_str) == 0) {
    error_msg = "Chord string is empty";
    goto chord_parse_error;
  }

  char *saveptr;

  // Since we are passing a string literal, it can't be modified. We need to dup the string and then free it.
  char *string_cpy = strdup(chord_str);
  char *tok = strtok_r(string_cpy, "|", &saveptr);

  while (tok != NULL) {
    Note note = parse_note(tok, volume);
    if (note.amplitude == 0.0) {
      error_msg = "Error parsing a note";
    }

    da_append(&chord, note);

    tok = strtok_r(NULL, "|", &saveptr);
  }

  free(string_cpy);
  return chord;

chord_parse_error:
  nob_log(NOB_ERROR, "There is something wrong with the chord string in: %s:%d at: %s", file, line, error_msg);
  return chord;
}

// Wave methods

Samples generate_pause(SongInfo info, Note pause) {
  Samples samples = {0};

  double secs = (60.0/info.bpm) * ( (double) info.sig.D / pause.duration);
  size_t total_samples = secs * info.sample_rate;

  for (size_t i = 0; i < total_samples; i++) {
    // 128 amplitude is the middle of 0-255 range, since it should be just silence
    da_append(&samples, (uint8_t)128.0);
  }
  return samples;
}

Samples generate_sine(SongInfo info, Note note) {
  Samples samples = {0};

  double secs = (60.0/info.bpm) * ( (double) info.sig.D / note.duration);
  size_t total_samples = secs * info.sample_rate;

  for (size_t i = 0; i < total_samples; i++) {
    double time = (double)i / info.sample_rate;
    da_append(&samples, (uint8_t)(128.0 + note.amplitude * sin(2.0 * M_PI * note.frequency * time)));
  }
  return samples;
}

Samples generate_square(SongInfo info, Note note) {
  Samples samples = {0};

  double secs = (60.0/info.bpm) * ( (double) info.sig.D / note.duration);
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

  double secs = (60.0/info.bpm) * ( (double) info.sig.D / note.duration);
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

  double secs = (60.0/info.bpm) * ( (double) info.sig.D / note.duration);
  size_t total_samples = (size_t) secs * info.sample_rate;

  for (size_t i = 0; i < total_samples; i++) {
    uint8_t sample = (uint8_t) note.amplitude * (2.0 * fmod((double) i * note.frequency / info.sample_rate, 1.0)) - 1;
    da_append(&samples, sample);
  }
  return samples;
}

Samples generate_noise(SongInfo info, double amplitude, NoteDuration duration) {
  Samples samples = {0};
  amplitude = 127.0 * amplitude / 100;

  double secs = (60.0/info.bpm) * ( (double) info.sig.D / duration);
  size_t total_samples = (size_t) secs * info.sample_rate;

  for (size_t i = 0; i < total_samples; i++) {
    uint8_t sample = (uint8_t) (rand() % (int) ((2 * amplitude + 1) - amplitude));
    da_append(&samples, sample);
  }
  return samples;
}

// Track methods

void track_add(Track *track, const char *str, NoteDuration, WaveType type);

// Test purposes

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

// File methods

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
