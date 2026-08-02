//Create an algorithm that sort a playlist by features
// we have to read the dataset and create an alogrithm

#include "russianboy.h"
#include<stdio.h>
#include<stdlib.h>
int main(){

    FILE *dataset = NULL;
    dataset = fopen("dataset/Spotify-Data-Analysis/spotify.csv", "r");

    print_tracks(serialize_tracks("dataset/Spotify-Data-Analysis/spotify.csv", 10), 10);
    return 0;
}
