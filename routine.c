#include "philosophers.h"

static void take_forks(t_philo *philo)
{
    if (philo->id % 2 == 0)
    {
        pthread_mutex_lock(philo->left_fork);
        log_action(philo, "has taken left fork");
        pthread_mutex_lock(philo->right_fork);
        log_action(philo, "has taken right fork");
    }
    else
    {
        pthread_mutex_lock(philo->right_fork);
        log_action(philo, "has taken right fork");
        pthread_mutex_lock(philo->left_fork);
        log_action(philo, "has taken left fork");
    }
}

static void release_forks(t_philo *philo)
{
    pthread_mutex_unlock(philo->left_fork);
    pthread_mutex_unlock(philo->right_fork);
}

void *routine(void *arg)
{
    t_philo *philo = (t_philo *)arg;

    pthread_mutex_lock(&philo->table->start_mutex);
    pthread_mutex_unlock(&philo->table->start_mutex);
    if (philo->id % 2 == 0)
        think(philo);
    while (true)
    {
        pthread_mutex_lock(&philo->table->sim_mutex);
        if (philo->table->sim_end)
        {
            pthread_mutex_unlock(&philo->table->sim_mutex);
            break;
        }
        pthread_mutex_unlock(&philo->table->sim_mutex);
        take_forks(philo);
        eat(philo);
        release_forks(philo);
        if (philo->table->meal_goal != -1 && 
            philo->meals_eaten >= philo->table->meal_goal)
            break;
        philo_sleep(philo);
        think(philo);
    }
    return NULL;
}