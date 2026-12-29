#define _DEFAULT_SOURCE
#include "region_alloc.h"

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
    return NULL;
}

void ra_destroy(ra_region_t* r){

}

void ra_warmup(ra_region_t* r){

}

//--------------------ALLOCATION FUNCTIONS------------------------------------

void* ra_alloc(ra_region_t* r, size_t size, size_t align){
    return NULL;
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



