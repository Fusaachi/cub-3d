/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 15:41:52 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/24 13:28:30 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# include "../cub3d.h"

typedef struct s_text	t_text;
typedef struct s_cub3d	t_cub3d;
typedef struct s_vec3	t_vec3;
typedef struct s_data	t_data;
typedef struct s_player	t_player;
typedef struct s_img	t_img;

//EPUR
int		epur_len(char *str);
char	*epur_strcpy( char *src, char *dest, int len);
char	*epur(char *str);
int		skip_space(char *str);
int		skip_end(char *str);

//FREE
void	free_str(char **str);
void	free_path(t_cub3d *cub3d);
void	free_textures(t_data *data, t_cub3d *cub3d);
void	free_path(t_cub3d *cub3d);
void	exit_game(t_data *data);

//INIT
void	init_cub3d(t_cub3d *cub3d);
void	init_alltext(t_cub3d *cub3d);
void	init_text(t_text *txt, char *name);
void	init_color(t_vec3 *vec3, char *name);
int		init_map(t_cub3d *cub3d);
void	init_player(t_player *player);
void	init_player2(t_player *player);
int		init_images(t_data *data, t_cub3d *cub3d);

//IS
bool	is_space(char c);
bool	is_player(char c);
int		is_good_carac(t_cub3d *cub3d, t_player *player);

char	**splitfiles(char const *s, char c, size_t i, size_t j);
char	**splitcolor(char const *s, char c, size_t i, size_t j);

int		render(t_data *data);
void	pixel_put(t_img *img, int x, int y, int color);
void	put_minimap(t_data *data);

#endif