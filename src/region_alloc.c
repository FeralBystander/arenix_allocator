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
    
    // accounting
    size_t requested;
    size_t peak;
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

    if(capacity > SIZE_MAX -4095)return NULL;

    capacity = (capacity + 4095) & ~(size_t)4095;

    ra_region_t* r = malloc(sizeof(*r));
    if(r == NULL) return NULL;

    

    r->chunk_start = aligned_alloc(4096,capacity);
    if(r->chunk_start == NULL) {
        free(r);
        return NULL;
    }

    r->total =capacity;
    r->max_capacity = max;
    r->used = 0;
    r->requested =0;
    r->peak =0;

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
    if((align & (align-1))!= 0 || align > 4096) return NULL; //checking for valid align

    size_t start = (r->used + align-1) & ~(align-1); // chunk start is already aligned so aligning offset guarantees proper align
    if(size > r->total -start) return NULL; 
    if(r->max_capacity !=0)
        if(start> r->max_capacity || size > r->max_capacity-start) return NULL;

    r->used = start+size;
    r->requested += size;
    if(r->used > r->peak) r->peak = r->used;
    return r->chunk_start + start;
    


}

void* ra_alloc_ex(ra_region_t* r, const ra_request_t* req){
    return ra_alloc(r, req->size,req->align);
}

void  ra_free(ra_region_t* r, void* p, size_t size){
    
}

//--------------------BULK RELEASE FUNCTIONS----------------------------------

ra_marker_t  ra_mark(ra_region_t* r){
    ra_marker_t marker = {0};
    marker.opaque[0] = r->used; // opaque[0] = currently used space
    marker.opaque[1] = r->requested; // opaque[1] = total requested space
    return marker;
}

void ra_rewind(ra_region_t* r, ra_marker_t m){
    r->used = m.opaque[0];
    r->requested = m.opaque[1];
    
}

void ra_reset(ra_region_t* r){
    r->used = 0;
    r->requested = 0;
}

void ra_epoch_advance(ra_region_t* r){

}

//--------------------INTROSPECTION FUNCTIONS---------------------------------

void ra_get_stats(const ra_region_t* r, ra_stats_t* out){
    out->bytes_requested = r->requested;
    out-> bytes_used = r->used;
    out-> peak_bytes_used = r->peak;
    out-> bytes_reserved = sizeof(*r) + r->total;
    out-> chunk_count = 1;
    out -> slow_path_count = 0;
    out->reserved[0] = 0;
    out -> reserved[1] = 0;
}



