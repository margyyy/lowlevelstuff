#include "russianboy.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *extract_one_token(char *row){
    row = strtok(NULL, ",");
    return row;
}

void consume_token(char *row, FILE *dataset, char *token){
    fgets(row, 1000, dataset);
    token = strtok(row, ",");
}
Track create_track(char *row){
    Track t;

    strcpy(t.track_id, extract_one_token(row));
    strcpy(t.artists, extract_one_token(row));

    strcpy(t.album_name, extract_one_token(row));
    strcpy(t.track_name, extract_one_token(row));

    t.popularity = (unsigned int)atoi(extract_one_token(row));
    t.duration_ms = (unsigned int)atoi(extract_one_token(row));

    char *token = extract_one_token(row);
    t.is_explicit = strcmp(token, "True") == 0;

    t.danceability = atof(extract_one_token(row));
    t.energy = atof(extract_one_token(row));

    t.key = atoi(extract_one_token(row));
    t.loudness = atof(extract_one_token(row));

    t.mode = atoi(extract_one_token(row));

    t.speechiness = atof(extract_one_token(row));
    t.acousticness = atof(extract_one_token(row));
    t.instrumentalness = atof(extract_one_token(row));
    t.liveness = atof(extract_one_token(row));
    t.valence = atof(extract_one_token(row));
    t.tempo = atof(extract_one_token(row));

    t.time_signature = (unsigned int)atoi(extract_one_token(row));

    strcpy(t.track_genre, extract_one_token(row));

    return t;
}
Track *serialize_tracks(char *file, int num_tracks)
{
    FILE *dataset = NULL;
    Track *tracks = malloc(num_tracks * sizeof(*tracks));

    dataset = fopen(file, "r");
    char row[1000];
    char *token;
    int count = 0;

    if(dataset == NULL){
        exit(1);
    }

    //consume one token to remove the first row
    consume_token(row, dataset, token);

    while (count != num_tracks)
    {
        fgets(row, 1000, dataset);
        token = strtok(row, ",");
        tracks[count] = create_track(row);
        count++;
    }
    return tracks;
}

void print_tracks(Track *tracks, int num_tracks) {

    if (tracks == NULL)
        return;

    for (size_t i = 0; i < num_tracks; i++) {
        const Track *t = &tracks[i];

        printf("--- Track number %d ---\n", i + 1);
        printf("Track ID >> %s\n", t->track_id);
        printf("Artists >> %s\n", t->artists);
        printf("Album >> %s\n", t->album_name);
        printf("Track name >> %s\n", t->track_name);
        printf("Popularity >> %u\n", t->popularity);
        printf("Duration >> %u ms\n", t->duration_ms);
        printf("Explicit >> %s\n", t->is_explicit ? "true" : "false");
        printf("Danceability >> %.6f\n", t->danceability);
        printf("Energy >> %.6f\n", t->energy);
        printf("Key >> %d\n", t->key);
        printf("Loudness >> %.6f\n", t->loudness);
        printf("Mode >> %s\n", t->mode ? "true" : "false");
        printf("Speechiness >> %.6f\n", t->speechiness);
        printf("Acousticness >> %.6f\n", t->acousticness);
        printf("Instrumentalness >> %.6f\n", t->instrumentalness);
        printf("Liveness >> %.6f\n", t->liveness);
        printf("Valence >> %.6f\n", t->valence);
        printf("Tempo >> %.6f\n", t->tempo);
        printf("Time signature >> %u\n", t->time_signature);
        printf("Genre >> %s\n", t->track_genre);
    }
}

void swap_tracks(Track *xt, Track *yt){
    Track temp = *xt;
    *xt = *yt;
    *yt = temp;
}

void sort_by_danceability_asc(Track *tracks, int num_tracks){
    bool swapped;
    for(int i = 0; i < num_tracks - 1; i++){
        swapped = false;
        for(int j = 0; j < num_tracks - i - 1; j++){
            if(tracks[j].danceability > tracks[j + 1].danceability){
                    swap_tracks(&tracks[j], &tracks[j + 1]);
                    swapped = true;
                }
        }
        if(swapped == false) break;
    }
}

void sort_by_danceability_desc(Track *tracks, int num_tracks){
    bool swapped;
    for(int i = 0; i < num_tracks - 1; i++){
        swapped = false;
        for(int j = 0; j < num_tracks - i - 1; j++){
            if(tracks[j].danceability < tracks[j + 1].danceability){
                    swap_tracks(&tracks[j], &tracks[j + 1]);
                    swapped = true;
                }
        }
        if(swapped == false) break;
    }
}
