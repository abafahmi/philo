#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <stdbool.h>

typedef pthread_mutex_t p_mutex_t;
typedef struct timeval t_timeval;

typedef struct s_table {
    int             num_philos;     
    int             time_to_die;     
    int             time_to_eat;     
    int             time_to_sleep;   
    int             meal_goal;      
    p_mutex_t       *forks;          
    p_mutex_t       start_mutex;
    p_mutex_t       print_mutex;    
    p_mutex_t       sim_mutex;       
    pthread_t       supervisor;
    bool            sim_end;        
    time_t          start_time;      
    struct s_philo  **philos;        
} t_table;

typedef struct s_philo {
    int             id;        
    pthread_t       thread;        
    p_mutex_t       *left_fork;     
    p_mutex_t       *right_fork;    
    p_mutex_t       meal_mutex;    
    time_t          last_meal_time; 
    int             meals_eaten;
    p_mutex_t       status_mutex;   
    bool            is_alive;       
    struct s_table  *table;         
} t_philo;

//ft_func
int	ft_atoi(const char *nptr);
void	ft_putstr_fd(char *s, int fd);
int	is_space(int c);
int	is_digit(int c);
void	ft_bzero(void *s, size_t n);

//error
void error(char *msg, t_table *table);
void errorpro(char *msg, t_table *table);
void    errorpromax(char *msg, t_table *table);
//phelosophers
time_t	get_time(void);
//actions
void log_action(t_philo *philo, const char *msg);
void precise_usleep(time_t microseconds);
void eat(t_philo *philo);
void think(t_philo *philo);
void philo_sleep(t_philo *philo);
//parsing
void	check_args(char *str);
void	*ft_calloc(size_t nmemb, size_t size);

//dialectic_dinner
p_mutex_t *init_forks(t_table *table);
t_philo **init_philos_data(t_table *table);
void    int_mutex(t_table *table);

//routine
void *routine(void *arg);

//startandstop_r
void    start_routine(t_table *table);
void	stop_routine(t_table *table);


//super_v
void    *supervisor_routin(void *arg);

#endif