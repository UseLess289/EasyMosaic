#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <assert.h>

float get_fov(float width, float focal) {
    return 2*atan(width/(2*focal)) * (180/3.14159265358);
}

// this simplifies a lot : taking photos with a fixed coverage pourcecntage is similar than taking photos side by side with a smaller fov
float get_effective_fov(float fov, float coverage){
    if (coverage < 0.0f || coverage >= 1.0f) {
        fprintf(stderr, "Error: coverage must be in [0, 1[.\n");
        exit(EXIT_FAILURE);
    }
    return fov * (1.0f - coverage);
}

int estimate_nb_photos(int photos_per_frame, float effective_fov, float wanted_fov) {
    if (effective_fov <= 0.0f) {
        fprintf(stderr, "Error: effective_fov must be > 0.\n");
        exit(EXIT_FAILURE);
    }
    else if (wanted_fov <= effective_fov) return 1;
    return (int)floorf(wanted_fov / effective_fov) * photos_per_frame;
}

// As a first step, we choose to make half of the photos "offset" (covering
// the mosaic at increasing angles) and half "centered" (angle 0).
// res must point to an array of length n (angles in degrees, float).
// n           : total number of photos to take (length of res)
// wanted_fov  : total field of view to cover
// angle 0 is defined as the direction where the camera is centered on the object.
void compute_positions(float* res, int n, float wanted_fov, int photos_per_frame, float effective_fov) {
    float start = -wanted_fov / 2.0f;

    // Number of distinct offset angles we can fit in n/2 slots.
    int nb_offset_frames = (photos_per_frame > 0) ? (n / 2) / photos_per_frame : 0;

    int idx = 0;
    for (int frame = 0; frame < nb_offset_frames; frame++) {
        float angle = start + effective_fov * frame;
        for (int j = 0; j < photos_per_frame; j++) {
            res[idx++] = angle;
        }
    }

    // Fill the rest with centered photos.
    for (; idx < n; idx++) {
        res[idx] = 0.0f;
    }
}

// Formats a decimal-degree value as "D° M′ S″" (e.g. -1.5 -> "-1° 30′ 0.0″")
void format_dms(float degrees, char *buf, size_t bufsize) {
    char sign = (degrees < 0.0f) ? '-' : '+';
    float a = fabsf(degrees);
    int d = (int)a;
    float m_full = (a - d) * 60.0f;
    int m = (int)m_full;
    float s = (m_full - m) * 60.0f;
    snprintf(buf, bufsize, "%c%d\xC2\xB0 %d\xE2\x80\xB2 %.1f\xE2\x80\xB3", sign, d, m, s);
}

int main(void) {
    float wanted_fov;
    printf("Enter the field of view of the result (degrees):\n");
    if (scanf("%f", &wanted_fov) != 1) { fprintf(stderr, "Invalid input.\n"); return EXIT_FAILURE; }

    float coverage;
    printf("Enter the coverage/overlap as a fraction (between 0 and 1):\n");
    if (scanf("%f", &coverage) != 1) { fprintf(stderr, "Invalid input.\n"); return EXIT_FAILURE; }

    float width;
    printf("Enter the width of the sensor (in mm):\n");
    if (scanf("%f", &width) != 1) { fprintf(stderr, "Invalid input.\n"); return EXIT_FAILURE; }

    float focal;
    printf("Enter the focal length (in mm):\n");
    if (scanf("%f", &focal) != 1) { fprintf(stderr, "Invalid input.\n"); return EXIT_FAILURE; }

    int photos_per_frame;
    printf("Enter the number of photos to take for each frame:\n");
    if (scanf("%d", &photos_per_frame) != 1 || photos_per_frame <= 0) {
        fprintf(stderr, "Invalid input.\n");
        return EXIT_FAILURE;
    }

    float fov = get_fov(width, focal);
    float effective_fov = get_effective_fov(fov, coverage);
    int nb_photos = estimate_nb_photos(photos_per_frame, effective_fov, wanted_fov);

    char dms[32];
    format_dms(fov, dms, sizeof(dms));
    printf("Your FOV is: %s\n", dms);

    if (nb_photos <= 0) {
        fprintf(stderr, "Computed zero or negative photos; check your inputs.\n");
        return EXIT_FAILURE;
    }

    float* res = malloc(sizeof(*res) * (size_t)nb_photos);
    if (!res) { fprintf(stderr, "Allocation failed.\n"); return EXIT_FAILURE; }

    compute_positions(res, nb_photos, wanted_fov, photos_per_frame, effective_fov);

    for (int k = 0; k < nb_photos; k++) {
        printf("Position %d : %f\n", k, res[k]);
    }

    free(res);
    res = NULL;
    return EXIT_SUCCESS;
}
