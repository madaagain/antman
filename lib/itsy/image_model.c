/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Image model: residual coding around a median edge predictor, with
** contexts built from neighbouring errors and alternative predictors
*/

#include "models.h"

/*
** LOCO-I median edge detector.
*/
static int predict_median(const neighbors_t *near)
{
    int low = near->west < near->north ? near->west : near->north;
    int high = near->west < near->north ? near->north : near->west;

    if (near->north_west >= high)
        return low;
    if (near->north_west <= low)
        return high;
    return near->west + near->north - near->north_west;
}

static int measure_activity(const neighbors_t *near)
{
    int activity = 0;
    int spread = get_distance(near->west, near->north_west)
        + get_distance(near->north, near->north_west)
        + get_distance(near->north, near->north_east);

    while (spread > 0 && activity < 15) {
        spread >>= 1;
        activity++;
    }
    return activity;
}

static uint32_t hash_pair(uint32_t seed, int first, int second)
{
    return hash_combine(hash_combine(seed, first & 0xffff), second & 0xffff);
}

static void fill_secondary_hashes(const neighbors_t *near, int median,
    uint32_t seed, uint32_t *hashes)
{
    int west = near->west * 2 - near->west_west;
    int north = near->north * 2 - near->north_north;

    if (near->channel > 0) {
        west = near->west + near->previous - near->previous_west;
        north = near->north + near->previous - near->previous_north;
    }
    hashes[3] = hash_pair(seed + 3, quantize_difference(clamp_sample(west)
        - median), quantize_difference(clamp_sample(north) - median));
    hashes[4] = hash_pair(seed + 4, quantize_difference(near->west
        + near->north - near->north_west - median),
        quantize_difference(near->north_east - near->north));
    hashes[5] = hash_pair(seed + 5, quantize_difference(near->west
        - near->north_west), quantize_difference(near->north
        - near->north_west));
    hashes[2] = hash_pair(seed + 2, near->error_previous,
        quantize_difference(near->error_north));
    hashes[6] = hash_pair(seed + 6, near->error_west, near->error_north);
}

/*
** Fills the contexts and returns the prediction the residual is based on.
*/
int compute_sample_context(const image_state_t *state,
    model_context_t *context)
{
    neighbors_t near;
    uint32_t seed;
    int median;
    int activity;

    gather_neighbors(state, &near);
    seed = hash_combine(SAMPLE_SEED, near.channel);
    median = clamp_sample(predict_median(&near) + near.error_previous / 2);
    activity = measure_activity(&near);
    context->hashes[0] = hash_combine(seed, median);
    context->hashes[1] = hash_pair(seed + 1, activity,
        quantize_difference(near.error_previous) * 16
        + quantize_difference(near.error_west));
    fill_secondary_hashes(&near, median, seed, context->hashes);
    context->hashes[7] = hash_pair(seed + 7, near.west >> 3, near.north >> 3);
    context->selector = near.channel * 16 + activity;
    context->apm_context = median;
    return median;
}
