#include "philosophers.h"

p_mutex_t *init_forks(t_table *table)
{
    p_mutex_t *forks;
    int     i;

    forks = malloc(sizeof(p_mutex_t) * table->num_philos);
    if (!forks)
        error("Error allocatiot", table);
    i = 0;
    while (i < table->num_philos)
    {
        if (pthread_mutex_init(&forks[i], NULL) != 0)
        {
            while (--i >= 0)
                pthread_mutex_destroy(&forks[i]);
            free(forks);
            error("Error Mutex", table);
        }
        i++;
    }
    return (forks);
}

void    int_mutex(t_table *table)
{
    if (pthread_mutex_init(&table->print_mutex, NULL) != 0)
        errorpro("Error Mutex", table);
    if (pthread_mutex_init(&table->sim_mutex, NULL) != 0)
        errorpro("Error Mutex", table);
    if (pthread_mutex_init(&table->start_mutex, NULL) != 0)
        errorpro("Error Mutex", table);
}

void    in_mutex_philo(t_philo **philos, t_table *table, int i)
{
    if(pthread_mutex_init(&philos[i]->meal_mutex, NULL) != 0)
        errorpromax("Error Mutex", table);
    if(pthread_mutex_init(&philos[i]->status_mutex, NULL) != 0)
        errorpromax("Error Mutex", table);
}

void    landr_forks(t_table *table, t_philo **philos, int i)
{
    philos[i]->right_fork = &table->forks[i];
    if (i == table->num_philos - 1)
        philos[i]->left_fork = &table->forks[0];
    else
        philos[i]->left_fork = &table->forks[i + 1];
}


t_philo **init_philos_data(t_table *table)
{
    t_philo **philos;
    int         i;

    philos = ft_calloc(sizeof(t_philo *), table->num_philos);
    if (!philos)
        errorpro("Error Allocation", table);
    i = 0;
    while (i < table->num_philos)
    {
        philos[i] = ft_calloc(sizeof(t_philo), 1);
        if (!philos[i])
            errorpromax("Error Allocation", table);
        philos[i]->id = i + 1;
        philos[i]->meals_eaten = 0;
        philos[i]->is_alive = true;
        landr_forks(table, philos, i);
        philos[i]->last_meal_time = 0;
        in_mutex_philo(philos, table, i);
        philos[i]->table = table;
        i++;
    }
    return (philos);
}