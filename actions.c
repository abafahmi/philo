#include "philosophers.h"

void log_action(t_philo *philo, const char *msg)
{
    pthread_mutex_lock(&philo->table->print_mutex);
    if (!philo->table->sim_end)
        printf("%ld %d %s\n", 
               get_time() - philo->table->start_time,
               philo->id, msg);
    pthread_mutex_unlock(&philo->table->print_mutex);
}

void precise_usleep(time_t microseconds)
{
    time_t start = get_time();
    while (get_time() - start < microseconds)
        usleep(100);
}

void eat(t_philo *philo)
{
    pthread_mutex_lock(&philo->meal_mutex);
    philo->last_meal_time = get_time();
    philo->meals_eaten++;
    pthread_mutex_unlock(&philo->meal_mutex);
    
    log_action(philo, "is eating");
    precise_usleep(philo->table->time_to_eat);
}

void think(t_philo *philo)
{
    log_action(philo, "is thinking");
    if (philo->table->num_philos % 2 == 1)
        usleep(philo->table->time_to_eat * 0.75);
}

void philo_sleep(t_philo *philo)
{
    log_action(philo, "is sleeping");
    precise_usleep(philo->table->time_to_sleep);
}