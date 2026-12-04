/*
 * CS1002: Programming Fundamentals
 * Question 2: 3D Fast Fourier Transform (FFT) with Pointer Mapping
 * Author: Aman Kumar
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.142
#endif

void fft1D(float *real, float *imag, int N) {
    int i, j, k, len, halfLen;
    float angle, wReal, wImag, uReal, uImag, tReal, tImag, temp;

    if (N <= 1) return;

    if ((N & (N - 1)) == 0) {
        j = 0;
        for (i = 1; i < N; i++) {
            int bit = N >> 1;
            while (j & bit) {
                j ^= bit;
                bit >>= 1;
            }
            j ^= bit;

            if (i < j) {
                temp = real[i]; real[i] = real[j]; real[j] = temp;
                temp = imag[i]; imag[i] = imag[j]; imag[j] = temp;
            }
        }

        for (len = 2; len <= N; len <<= 1) {
            halfLen = len >> 1;
            angle = (float)(-2.0 * M_PI / len);
            wReal = cosf(angle);
            wImag = sinf(angle);

            for (i = 0; i < N; i += len) {
                uReal = 1.0f;
                uImag = 0.0f;
                for (k = 0; k < halfLen; k++) {
                    int evenIdx = i + k;
                    int oddIdx = i + k + halfLen;

                    tReal = uReal * real[oddIdx] - uImag * imag[oddIdx];
                    tImag = uReal * imag[oddIdx] + uImag * real[oddIdx];

                    real[oddIdx] = real[evenIdx] - tReal;
                    imag[oddIdx] = imag[evenIdx] - tImag;
                    real[evenIdx] += tReal;
                    imag[evenIdx] += tImag;

                    temp = uReal * wReal - uImag * wImag;
                    uImag = uReal * wImag + uImag * wReal;
                    uReal = temp;
                }
            }
        }
    } else {
        float *outR = (float *)malloc(N * sizeof(float));
        float *outI = (float *)malloc(N * sizeof(float));
        for (k = 0; k < N; k++) {
            outR[k] = 0.0f;
            outI[k] = 0.0f;
            for (i = 0; i < N; i++) {
                angle = (float)(-2.0 * M_PI * k * i / N);
                outR[k] += real[i] * cosf(angle) - imag[i] * sinf(angle);
                outI[k] += real[i] * sinf(angle) + imag[i] * cosf(angle);
            }
        }
        for (k = 0; k < N; k++) {
            real[k] = outR[k];
            imag[k] = outI[k];
        }
        free(outR);
        free(outI);
    }
}

void fft2D(float **real_sheet, float **imag_sheet, int N) {
    int i, r, c;
    float *col_real = (float *)malloc(N * sizeof(float));
    float *col_imag = (float *)malloc(N * sizeof(float));

    if (col_real == NULL || col_imag == NULL) {
        fprintf(stderr, "Error: Column buffer allocation failed in fft2D.\n");
        exit(EXIT_FAILURE);
    }

    /* 1. Apply 1D-FFT along all rows */
    for (i = 0; i < N; i++) {
        fft1D(real_sheet[i], imag_sheet[i], N);
    }

    for (c = 0; c < N; c++) {
        for (r = 0; r < N; r++) {
            col_real[r] = real_sheet[r][c];
            col_imag[r] = imag_sheet[r][c];
        }

        fft1D(col_real, col_imag, N);

        for (r = 0; r < N; r++) {
            real_sheet[r][c] = col_real[r];
            imag_sheet[r][c] = col_imag[r];
        }
    }

    free(col_real);
    free(col_imag);
}

float ***createMapped3DVolume(int N, float **backing_block) {
    int z, y;
    float ***vol;

    *backing_block = (float *)calloc((size_t)N * N * N, sizeof(float));
    vol = (float ***)malloc(N * sizeof(float **));

    if (*backing_block == NULL || vol == NULL) {
        fprintf(stderr, "Error: 3D volume allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    for (z = 0; z < N; z++) {
        vol[z] = (float **)malloc(N * sizeof(float *));
        if (vol[z] == NULL) {
            fprintf(stderr, "Error: Sheet pointer allocation failed.\n");
            exit(EXIT_FAILURE);
        }
        for (y = 0; y < N; y++) {
            /* Map row pointer directly into contiguous 1D array offset */
            vol[z][y] = &((*backing_block)[(z * N + y) * N]);
        }
    }
    return vol;
}

/* Frees 3D pointer hierarchy and backing 1D array */
void freeMapped3DVolume(float ***vol, float *backing_block, int N) {
    int z;
    if (vol != NULL) {
        for (z = 0; z < N; z++) {
            free(vol[z]);
        }
        free(vol);
    }
    free(backing_block);
}

int main(int argc, char *argv[]) {
    const char *filename = (argc >= 2) ? argv[1] : "grid3d.txt";
    FILE *fp;
    int N, z, y, x;
    float *orig_real_data, *orig_imag_data;
    float ***orig_real, ***orig_imag;
    float *trans_real_data, *trans_imag_data;
    float ***trans_real, ***trans_imag;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open '%s'.\n", filename);
        return EXIT_FAILURE;
    }

    if (fscanf(fp, "%d", &N) != 1 || N <= 0) {
        fprintf(stderr, "Error: Invalid volume dimension N.\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    orig_real = createMapped3DVolume(N, &orig_real_data);
    orig_imag = createMapped3DVolume(N, &orig_imag_data);

    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) {
            for (x = 0; x < N; x++) {
                if (fscanf(fp, "%f", &orig_real[z][y][x]) != 1) {
                    fprintf(stderr, "Error: Insufficient 3D grid data.\n");
                    freeMapped3DVolume(orig_real, orig_real_data, N);
                    freeMapped3DVolume(orig_imag, orig_imag_data, N);
                    fclose(fp);
                    return EXIT_FAILURE;
                }
                orig_imag[z][y][x] = 0.0f;
            }
        }
    }
    fclose(fp);

    for (z = 0; z < N; z++) {
        fft2D(orig_real[z], orig_imag[z], N);
    }

    trans_real = createMapped3DVolume(N, &trans_real_data);
    trans_imag = createMapped3DVolume(N, &trans_imag_data);

    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) {
            for (x = 0; x < N; x++) {
                trans_real[z][y][x] = orig_real[x][y][z];
                trans_imag[z][y][x] = orig_imag[x][y][z];
            }
        }
    }

    for (z = 0; z < N; z++) {
        fft2D(trans_real[z], trans_imag[z], N);
    }

    printf("Magnitude of Final 3D-FFT Frequency Spectrum Slice at z = 0:\n");
    for (y = 0; y < N; y++) {
        for (x = 0; x < N; x++) {
            float re = trans_real[0][y][x];
            float im = trans_imag[0][y][x];
            float magnitude = sqrtf(re * re + im * im);
            printf("%10.4f ", magnitude);
        }
        printf("\n");
    }

    freeMapped3DVolume(orig_real, orig_real_data, N);
    freeMapped3DVolume(orig_imag, orig_imag_data, N);
    freeMapped3DVolume(trans_real, trans_real_data, N);
    freeMapped3DVolume(trans_imag, trans_imag_data, N);

    return EXIT_SUCCESS;
}



