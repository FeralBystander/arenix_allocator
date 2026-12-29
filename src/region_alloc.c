#define _DEFAULT_SOURCE
#include "region_alloc.h"
#include <stdlib.h>
#include <stdint.h>

//--------------------STRUCT DEFINITION---------------------------------------

struct ra_region {
    char* chunk_start;  //char pointer used for easy pointer arithmetic
    size_t used;
    size_t total;
    size_t max_capacity;
};

//--------------------IDENTITY FUNCTIONS--------------------------------------

const char* ra_name(void){
    return "fast_allocator";
}

uint32_t ra_api_version(void){
    return RA_API_VERSION;
}

uint32_t ra_capabilities(void){ 
    return 0;  // No optional capabilities implemented yet
}

//--------------------LIFECYCLE FUNCTIONS-------------------------------------

ra_region_t* ra_create(const ra_config_t* cfg){
    size_t capacity=0;
    size_t max=0;

    if(cfg != NULL){
        capacity = cfg-> capacity;
        max = cfg-> max_capacity;
        if(max !=0 && max < capacity)return NULL;
    }

    if(capacity == 0) capacity = 64*1024;
    if(max !=0 && capacity > max)capacity = max;

    ra_region_t* r = malloc(sizeof(*r));
    if(r == NULL) return NULL;

    r->chunk_start = malloc(capacity);
    if(r->chunk_start == NULL) {
        free(r);
        return NULL;
    }

    r->total =capacity;
    r->max_capacity = max;
    r->used = 0;

    return r;

}

void ra_destroy(ra_region_t* r){
    if(r == NULL){
        return;
    }
    if(r->chunk_start !=NULL){
        free(r->chunk_start);
    }
    free(r);
    return;
}

void ra_warmup(ra_region_t* r){

}

//--------------------ALLOCATION FUNCTIONS------------------------------------

void* ra_alloc(ra_region_t* r, size_t size, size_t align){
    if(align == 0)  align = 1;
    if((align & (align-1))!= 0 || align > 4096) return NULL;

    


}

void* ra_alloc_ex(ra_region_t* r, const ra_request_t* req){
    return NULL;
}

void  ra_free(ra_region_t* r, void* p, size_t size){
    
}

//--------------------BULK RELEASE FUNCTIONS----------------------------------

ra_marker_t  ra_mark(ra_region_t* r){
    ra_marker_t marker = {0};
    return marker;
}

void ra_rewind(ra_region_t* r, ra_marker_t m){

}

void ra_reset(ra_region_t* r){

}

void ra_epoch_advance(ra_region_t* r){

}

//--------------------INTROSPECTION FUNCTIONS---------------------------------

void ra_get_stats(const ra_region_t* r, ra_stats_t* out){

}



