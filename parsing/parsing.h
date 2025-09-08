/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 13:23:17 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/22 10:48:10 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "../cub3d.h"

typedef struct s_cub3d	t_cub3d;
typedef struct s_text	t_text;
typedef struct s_vec3	t_vec3;
typedef struct s_player	t_player;

//MAP
int		verif_map(t_cub3d *cub3d, t_player *player);
int		len_map(char **str, t_cub3d *cub3d);
int		caract_for_map(char c, t_cub3d *cub3d);
int		in_the_map(char c);
int		verif_0(char **map, char c, int i, int j);

//PARSING
int		verif_arg(int argc, char **argv, t_cub3d *cub3d);
int		verif_namefile(char *str);
int		verif_files(t_cub3d *cub3d);
char	*ft_init(char *cp);

//TEXTURES
int		verif_len_textures(t_cub3d *cub3d, int i, int j, int len);
int		verif_textures(t_cub3d *cub3d, int i, int j);
int		verif_err(char **color, t_cub3d *cub3d, int i, int j);
void	verif_key(t_cub3d *cub3d);
int		verif_dup_texture(t_cub3d *cub3d);

//TEXTURE_ASSIGN
int		textures_assign(char **str, t_cub3d *cub3d, int i, int len);
char	*cp_assign(char *str, t_text *text, t_cub3d *cub3d);
int		ceiling_floor_assign(char **color, t_cub3d *cub3d, t_vec3 *vec);
void	inc_err(t_cub3d *cub3d, char *str);

#endif