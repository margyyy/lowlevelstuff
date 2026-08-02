//Create an algorithm that sort a playlist by features
// we have to read the dataset and create an alogrithm

#include "russianboy.h"
#include<stdio.h>
#include<stdlib.h>
#define SONGS 5
int main(){

    FILE *dataset = NULL;
    dataset = fopen("dataset/Spotify-Data-Analysis/spotify.csv", "r");

    Track *tracks = serialize_tracks("dataset/Spotify-Data-Analysis/spotify.csv", SONGS);
    // print_tracks(tracks, SONGS);

    sort_by_danceability_asc(tracks, SONGS);
    print_tracks(tracks, SONGS);

    sort_by_danceability_desc(tracks, SONGS);
    print_tracks(tracks, SONGS);

    return 0;
}
