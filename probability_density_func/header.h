#pragma once
#ifndef HEADER_H
#define HEADER_H

void measure_static_int(int n);
void measure_static_float(int n);

void measure_dynamic_int(int n);
void measure_dynamic_float(int n);

void measure_vector_int(int n);
void measure_vector_float(int n);

void measure_malloc_int(int n);
void measure_malloc_float(int n);

#endif // HEADER_H
