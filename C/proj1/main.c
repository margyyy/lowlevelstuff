#include <stdio.h>
struct Packet {
    unsigned int source;
    unsigned int destination;
    unsigned short size;
    unsigned char flags;
};

void print(char* string){
    printf("%s\n", string);
};

void DEBUG(char* string){
    printf("DEBUG >> %s\n", string);
};

struct Packet *findLargest(const struct Packet *array) {
    struct Packet *largest = array;
    for(int i = 1; i < 3; i++) {
        if(array[i].size > largest->size) {
            largest = array + i;
        }
    }
    return largest;
}


struct Packet* createPackets(){
   static struct Packet array[3] = {
        {145829301, 583930012, 2, 'a'},
        {489201938, 123974666, 4, 'b'},
        {291234742, 999847212, 44, 'c'}
    };
    DEBUG("INIT!");
    return array;
};

void inspect_packet(const struct Packet *packet){
    printf("source = %d\n", packet->source);
    printf("destination = %d\n", packet->destination);
    printf("size = %d\n", packet->size);
    printf("flag = %c\n", packet->flags);
}

void print_packet(const struct Packet packet){
    printf("source = %d\n", packet.source);
    printf("destination = %d\n", packet.destination);
    printf("size = %d\n", packet.size);
    printf("flag = %c\n", packet.flags);
}

void mark_packet(struct Packet *packet, char flag){
    packet->flags = flag;
}

int main(){

    struct Packet *array = createPackets();
   // inspect_packet(array + 1);
    mark_packet(array + 2, 'a');
    inspect_packet(findLargest(array));
    return 0;
}
