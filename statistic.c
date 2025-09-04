/// \file statistic.c
/// \brief Централизованное хранилище статистики
///
/// \details
///

//----------------------------------------------------- Includes -------------------------------------------------------
#include "statistic.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
//------------------------------------------------------ Macros --------------------------------------------------------

#ifndef SERVICE_STATISTIC_SIZE
    #define SERVICE_STATISTIC_SIZE (10)
#endif

//----------------------------------------------------- Typedefs -------------------------------------------------------

typedef struct context_s
{
    statistic_record_s record[ SERVICE_STATISTIC_SIZE ];
} context_s;

static context_s context = {};

//---------------------------------------------------- Variables -------------------------------------------------------
//------------------------------------------------ Function prototypes -------------------------------------------------
//------------------------------------------------- Inline Functions ---------------------------------------------------
//------------------------------------------------- Static Functions ---------------------------------------------------
//---------------------------------------------------- Functions -------------------------------------------------------

/// \brief Регистрирует в модуле запись с заданным типом и именем
///
/// \param type тип записи \ref statistic_type_e
/// \param data указатель на данные
/// \param name имя записи. Полезно для идентификации записей одного типа
/// \return true - если удалось добавить запись
/// \return false - если не удалось (скорее всего нет места)
bool statistic_register(statistic_type_e type, void * data, const char * name)
{
    statistic_record_s * rec = statistic_record_get(STATISTIC_TYPE_EMPTY);

    bool retval = rec != NULL;
    if (retval)
    {
        *rec = (statistic_record_s) {
            .name = (char *)name,
            .data = data,
            .type = type,
        };
    }
    return retval;
}


/// \brief Подсчет количества элементов заданного типа
///
/// \param type тип записи \ref statistic_type_e
/// \return size_t - количество
size_t statistic_record_get_qty(statistic_type_e type)
{
    uint8_t idx = 0;
    for (size_t i = 0; i < SERVICE_STATISTIC_SIZE; i++)
    {
        if (context.record[ idx ].type == type)
        {
            idx++;
        }
    }
    return idx;
}


/// \brief Подсчет количества свободных ячеек
///
/// \param type
/// \return size_t
size_t statistic_record_get_available(statistic_type_e type)
{
    return SERVICE_STATISTIC_SIZE - statistic_record_get_qty(STATISTIC_TYPE_EMPTY);
}


/// \brief Найти первый элемент с заданным типом
/// \param type тип записи
/// \return statistic_record_s* указатель на элемент
statistic_record_s * statistic_record_get(statistic_type_e type)
{
    uint8_t idx = 0;

    while (idx < SERVICE_STATISTIC_SIZE && context.record[ idx ].type != type)
    {
        idx++;
    }

    if (idx < SERVICE_STATISTIC_SIZE)
    {
        return &context.record[ idx ];
    }
    return NULL;
}

/// \brief Найти следующий элемент с заданным типом
/// \param start запись от которой начинаем
/// \param type тип записи
/// \return statistic_record_s* указатель на элемент
statistic_record_s * statistic_record_get_next(statistic_record_s * start, statistic_type_e type)
{
    statistic_record_s * rec = start + 1;
    statistic_record_s * end = &context.record[ SERVICE_STATISTIC_SIZE - 1 ] + 1;

    while (rec < end && rec->type != type)
    {
        rec++;
    }

    if (rec != end)
    {
        return rec;
    }


    return NULL;
}


/// \brief Удаляет запись с заданным типом и именем
///
/// \param type тип записи \ref statistic_type_e
/// \param data указатель на данные
/// \param name имя записи.
/// \return true - если удалось удалить запись
/// \return false - если не удалось (скорее всего нет места)
bool statistic_remove(statistic_type_e type, void * data, const char * name)
{
    uint8_t idx = 0;
    while (idx < SERVICE_STATISTIC_SIZE)
    {
        if (context.record[ idx ].type == type    //
            && context.record[ idx ].data == data //
            && context.record[ idx ].name != NULL //
            && strcmp(context.record[ idx ].name, name) == 0)
        {
            break;
        }
        idx++;
    }

    bool retval = (idx < SERVICE_STATISTIC_SIZE);
    if (retval)
    {
        context.record[ idx ].type = STATISTIC_TYPE_EMPTY;

        retval = true;
    }

    return retval;
}

//--------------------------------------------------- End Of File ------------------------------------------------------
