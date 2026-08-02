#ifndef RUSSIANBOY_H
#define RUSSIANBOY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ARTISTS 16
#define MAX_ARTIST_NAME 128
#define MAX_TEXT 256
#define TRACK_ID_LENGTH 23
#define MAX_GENRE 64

//Track struct
typedef struct Track {
    size_t position_inside_the_dataset;
    char track_id[TRACK_ID_LENGTH];
    char artists[MAX_ARTIST_NAME];

    char album_name[MAX_TEXT];
    char track_name[MAX_TEXT];

    unsigned int popularity;
    unsigned int duration_ms;
    bool is_explicit;

    float danceability;
    float energy;

    int key;
    float loudness;
    bool mode;

    float speechiness;
    float acousticness;
    float instrumentalness;
    float liveness;
    float valence;
    float tempo;

    unsigned int time_signature;

    char track_genre[MAX_GENRE];
} Track;

//Serialize-Tokenize functions
Track *serialize_tracks(char *file, int num_tracks);
void print_tracks(Track *tracks, int num_tracks);
Track create_track(char *row);
char *extract_one_token(char *row);
void consume_one_token(char *row, FILE *dataset, char *toke);

//Sort functions
void sort_by_danceability_asc(Track *tracks, int num_tracks);
void sort_by_danceability_desc(Track *tracks, int num_tracks);

#endif
