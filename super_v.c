#include "philosophers.h"

void break_sim(t_table *table)
{
    pthread_mutex_lock(&table->sim_mutex);
    table->sim_end = true;
    pthread_mutex_unlock(&table->sim_mutex);
}

static int if_there_isadeied(t_table *table, int i, time_t time)
{
    if ((time - table->philos[i]->last_meal_time) 
                >= table->time_to_die)
    {
        break_sim(table);
        pthread_mutex_lock(&table->print_mutex);
        printf("%ld %d died\n", time - table->start_time,
                table->philos[i]->id);
        pthread_mutex_unlock(&table->print_mutex);
        pthread_mutex_unlock(&table->philos[i]->meal_mutex);
        return (1);
    }
    return (0);
}

static int check_philos(t_table *table)
{
    int i;
    time_t  current_time;

    i = 0;
    while (i < table->num_philos)
    {
        pthread_mutex_lock(&table->philos[i]->meal_mutex);
        current_time = get_time();
        if (if_there_isadeied(table, i, current_time))
            return (1);
        if (table->meal_goal != -1 && 
            table->philos[i]->meals_eaten < table->meal_goal)
            return (2);
        pthread_mutex_unlock(&table->philos[i]->meal_mutex);
        i++;
    }
    return (0);
}

void    *supervisor_routin(void *arg)
{
    t_table *table;
    int ret;

    ret = 0;
    table = (t_table *)arg;
    while (true)
    {
        usleep(1000);
        pthread_mutex_lock(&table->sim_mutex);
        if (table->sim_end)
        {
            pthread_mutex_unlock(&table->sim_mutex);
            break;
        }
        pthread_mutex_unlock(&table->sim_mutex);
        if (( ret = check_philos(table)) == 1)
            return (NULL);
        if (ret == 2 && table->meal_goal != -1)
        {
            break_sim(table);
            return (NULL);
        }
    }
    return (NULL);
}