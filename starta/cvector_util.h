#ifndef CVECTOR_UTIL_H_
#define CVECTOR_UTIL_H_

#include <cvector.h>

/**
 * @brief cvector_util_push_back_if_unique - adds an element to the end of the vector if it does not already exist in vector
 * @param vec - the vector
 * @param value - the value to add
 * @return void
 */
#define cvector_util_push_back_if_unique(vec, value)                                                  \
    do {                                                                                              \
        int value_exists = 0;                                                                         \
        for (size_t cv_util_pbiu_i__ = 0; cv_util_pbiu_i__ < cvector_size(vec); ++cv_util_pbiu_i__) { \
            if(vec[cv_util_pbiu_i__] == value){                                                       \
                value_exists = 1;                                                                     \
                break;                                                                                \
            }                                                                                         \
        }                                                                                             \
        if(!value_exists) {                                                                           \
            cvector_push_back(vec, value);                                                            \
        }                                                                                             \
    } while (0)

/**
 * @brief cvector_util_erase_value - removes the value from the vector
 * @param vec - the vector
 * @param value - the value to remove
 * @return void
 */
#define cvector_util_erase_value(vec, value)                                                       \
    do {                                                                                           \
        for (long cv_util_ev_i__ = cvector_size(vec) - 1; cv_util_ev_i__ >= 0; --cv_util_ev_i__) { \
            if(vec[cv_util_ev_i__] == value){                                                      \
                cvector_erase(vec, cv_util_ev_i__);                                                \
            }                                                                                      \
        }                                                                                          \
    } while (0)

#endif /* CVECTOR_UTIL_H_ */