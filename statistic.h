/// \file statistic.h
/// \brief
///
/// \details
///
//--------------------------------------------------- Include guards ---------------------------------------------------
#pragma once
//----------------------------------------------------- Includes -------------------------------------------------------

#include <stdbool.h>
#include <stddef.h>

//------------------------------------------------------ Macros --------------------------------------------------------
//----------------------------------------------------- Typedefs -------------------------------------------------------

typedef enum statistic_type_e
{
    STATISTIC_TYPE_EMPTY,
    STATISTIC_TYPE_FPS,
    STATISTIC_TYPE_U32_VALUE,
    STATISTIC_TYPE_STRING,
    STATISTIC_TYPE_PROGRESS,
} statistic_type_e;

typedef struct statistic_record_s
{
    statistic_type_e type;
    char * name;
    void * data;
} statistic_record_s;

//------------------------------------------------- Inline Functions ---------------------------------------------------
//------------------------------------------------ Function prototypes -------------------------------------------------

bool statistic_register(statistic_type_e type, void * data, const char * name);
bool statistic_remove(statistic_type_e type, void * data, const char * name);

size_t statistic_record_get_qty(statistic_type_e type);
size_t statistic_record_get_available(statistic_type_e type);

statistic_record_s * statistic_record_get(statistic_type_e type);
statistic_record_s * statistic_record_get_next(statistic_record_s * start, statistic_type_e type);

//--------------------------------------------------- End Of File ------------------------------------------------------
