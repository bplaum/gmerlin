/*****************************************************************
 * gmerlin - a general purpose multimedia framework and applications
 *
 * Copyright (c) 2001 - 2024 Members of the Gmerlin project
 * http://github.com/bplaum
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 * *****************************************************************/



/* Make gmerlin video filters from frei0r plugins.
 * See http://www.piksel.org/frei0r
 */

#include <config.h>

#include <dlfcn.h>
#include <string.h>


#include <gmerlin/utils.h>
#include <gmerlin/pluginregistry.h>
#include <bgfrei0r.h>
#include <frei0r.h>

#include <gmerlin/translation.h>

#include <gmerlin/log.h>
#define LOG_DOMAIN "frei0r"

static void
create_parameters(void * dll_handle, f0r_plugin_info_t * plugin_info, gavl_dictionary_t * ret)
  {
  int i;
  int num_digits;
  
  gavl_parameter_type_t type;
  gavl_value_t val_default;
  gavl_value_t val_min;
  gavl_value_t val_max;
  gavl_dictionary_t * param;
    
  f0r_instance_t (*construct) (unsigned int width, unsigned int height);
  f0r_instance_t (*destruct) (f0r_instance_t);
  f0r_instance_t instance;

  int (*init)();
  void (*deinit)();
  
  void (*get_param_info) (f0r_param_info_t *info, int param_index);
  void (*get_param_value) (f0r_instance_t instance,
                           f0r_param_t param, int param_index);
  
  f0r_param_info_t  param_info;
  
  if(!plugin_info->num_params)
    return;

  get_param_info = dlsym(dll_handle, "f0r_get_param_info");
  if(!get_param_info)
    {
    gavl_log(GAVL_LOG_ERROR, LOG_DOMAIN,
           "Cannot load frei0r plugin: %s", dlerror());
    return;
    }
  
  construct = dlsym(dll_handle, "f0r_construct");
  if(!construct)
    {
    gavl_log(GAVL_LOG_ERROR, LOG_DOMAIN,
           "Cannot load frei0r plugin: %s", dlerror());
    return;
    }
  destruct = dlsym(dll_handle, "f0r_destruct");
  if(!destruct)
    {
    gavl_log(GAVL_LOG_ERROR, LOG_DOMAIN,
           "Cannot load frei0r plugin: %s", dlerror());
    return;
    }
  get_param_value = dlsym(dll_handle, "f0r_get_param_value");
  if(!get_param_value)
    {
    gavl_log(GAVL_LOG_ERROR, LOG_DOMAIN,
           "Cannot load frei0r plugin: %s", dlerror());
    return;
    }
  
  init = dlsym(dll_handle, "f0r_init");
  deinit = dlsym(dll_handle, "f0r_deinit");

  if(init)
    init();

  /* Need to create an instance so we get the default values */
  instance = construct(32, 32);
  
  for(i = 0; i < plugin_info->num_params; i++)
    {
    num_digits = -1;
    
    gavl_value_init(&val_min);
    gavl_value_init(&val_max);
    gavl_value_init(&val_default);

    type = -1;
    
    memset(&param_info, 0, sizeof(param_info));
    get_param_info(&param_info, i);

    switch(param_info.type)
      {
      case F0R_PARAM_BOOL:
        {
        double val;
        get_param_value(instance, &val, i);
        if(val > 0.5)
          gavl_value_set_int(&val_default, 1);
        else
          gavl_value_set_int(&val_default, 0);
        type = BG_PARAMETER_CHECKBUTTON;
        break;
        }
      case F0R_PARAM_DOUBLE:
        {
        double val;
        get_param_value(instance, &val, i);
        gavl_value_set_float(&val_default, val);
        gavl_value_set_float(&val_min, 0.0);
        gavl_value_set_float(&val_max, 1.0);

        type = BG_PARAMETER_SLIDER_FLOAT;
        num_digits = 4;
        break;
        }
      case F0R_PARAM_COLOR:
        {
        double * col;
        f0r_param_color_t val;
        get_param_value(instance, &val, i);

        col = gavl_value_set_color_rgb(&val_default);
        
        col[0] = val.r;
        col[1] = val.g;
        col[2] = val.b;
        type = BG_PARAMETER_COLOR_RGB;
        break;
        }
      case F0R_PARAM_POSITION:
        {
        f0r_param_position_t val;
        double * pos = gavl_value_set_position(&val_default);;
        get_param_value(instance, &val, i);
        pos[0] = val.x;
        pos[1] = val.y;
        type = BG_PARAMETER_POSITION;
        num_digits = 4;
        break;
        }
      case F0R_PARAM_STRING:
        type = BG_PARAMETER_STRING;
        break;
      }

    if(type < 0)
      continue;
    

    param = gavl_parameter_append_param(ret, param_info.name, param_info.name, type);

    gavl_dictionary_set_string(param, GAVL_PARAMETER_HELP, param_info.explanation);
    gavl_dictionary_set_int(param, GAVL_PARAMETER_FLAGS, BG_PARAMETER_SYNC);

    if(num_digits >= 0)
      gavl_dictionary_set_int(param, GAVL_PARAMETER_NUM_DIGITS, num_digits);

    if(val_min.type != GAVL_TYPE_UNDEFINED)
      gavl_dictionary_set(param, GAVL_PARAMETER_MIN, &val_min);
      
    if(val_max.type != GAVL_TYPE_UNDEFINED)
      gavl_dictionary_set(param, GAVL_PARAMETER_MAX, &val_max);

    if(val_default.type != GAVL_TYPE_UNDEFINED)
      gavl_dictionary_set(param, GAVL_PARAMETER_DEFAULT, &val_default);
    
    }
  destruct(instance);

  if(deinit)
    deinit();
  
  }

bg_plugin_info_t *
bg_frei0r_get_info(void * dll_handle, const char * filename)
  {
  char * tmp_str;
  gavl_dictionary_t * params;
  bg_plugin_info_t * ret = NULL;
  f0r_plugin_info_t plugin_info;
  int flags = BG_PLUGIN_FILTER_1;
  void (*get_plugin_info)(f0r_plugin_info_t *info);

  get_plugin_info = dlsym(dll_handle, "f0r_get_plugin_info");
 
  if(!get_plugin_info)
    {
    gavl_log(GAVL_LOG_ERROR, LOG_DOMAIN, "Cannot load frei0r plugin: %s", dlerror());
    return ret;
    }
  memset(&plugin_info, 0, sizeof(plugin_info));
  get_plugin_info(&plugin_info);

  ret = calloc(1, sizeof(*ret));

  tmp_str = gavl_sprintf("bg_f0r_%s", plugin_info.name);
  bg_plugin_info_set_name(ret, tmp_str);
  free(tmp_str);

  tmp_str = gavl_sprintf("bg_f0r %s", plugin_info.name);
  bg_plugin_info_set_long_name(ret, tmp_str);
  free(tmp_str);

  bg_plugin_info_set_type(ret, BG_PLUGIN_FILTER_VIDEO);
  bg_plugin_info_set_api(ret, BG_PLUGIN_API_FREI0R);
  bg_plugin_info_set_module_filename(ret, filename);
  
  // fprintf(stderr, "Loading %s\n", ret->name);
  
  /* Check if we can use this at all */
  if(plugin_info.plugin_type != F0R_PLUGIN_TYPE_FILTER)
    {
    flags |= BG_PLUGIN_UNSUPPORTED;
    return ret;
    }

  bg_plugin_info_set_description_nocopy(ret, 
                                        gavl_sprintf(TRS("Author: %s\n%s"),
                                                     plugin_info.author,
                                                     plugin_info.explanation));

  params = bg_plugin_info_get_parameters_nc(ret);
  create_parameters(dll_handle, &plugin_info, params);

  if(!(gavl_parameter_num_params(params)))
    gavl_dictionary_set(&ret->dict, BG_PLUGIN_PARAMS, NULL);

  bg_plugin_info_set_flags(ret, flags);

  
  return ret;
  }

/* Plugin function wrappers */

typedef struct
  {
  /* Function pointers */
  
  f0r_instance_t (*construct) (unsigned int width, unsigned int height);
  void (*destruct) (f0r_instance_t instance);
  void (*set_param_value) (f0r_instance_t instance,
                           f0r_param_t param, int param_index);
  void (*update) (f0r_instance_t instance, double time,
                  const uint32_t *inframe, uint32_t *outframe);
  
  f0r_instance_t instance;
  f0r_plugin_info_t plugin_info;
  /* Parameter values are cached here */
  gavl_dictionary_t * section;

  gavl_video_frame_t * in_frame;
  gavl_video_frame_t * out_frame;
  
  gavl_video_format_t format;
  
  int do_swap;
  gavl_dictionary_t params;
  gavl_video_source_t * in_src;
  gavl_video_source_t * out_src;

  } frei0r_t;

static void set_parameter_instance(void * data,
                                   const char * name,
                                   const gavl_value_t * v)
  {
  int index = -1;
  int type = 0;
  frei0r_t * vp;
  const gavl_dictionary_t * param;

  if(!name)
    return;
  
  vp = (frei0r_t *)data;
  
  if(!(param = gavl_parameter_get_param_by_name(&vp->params, name, &index)) ||
     !(gavl_dictionary_get_int(param, GAVL_PARAMETER_TYPE, &type)))
    return;
  
  switch(type)
    {
    case BG_PARAMETER_CHECKBUTTON:
      {
      double val = v->v.i ? 1.0 : 0.0;
      vp->set_param_value(vp->instance, &val, index);
      break;
      }
    case BG_PARAMETER_SLIDER_FLOAT:
      {
      double val = v->v.d;
      vp->set_param_value(vp->instance, &val, index);
      break;
      }
    case BG_PARAMETER_COLOR_RGB:
      {
      f0r_param_color_t val;
      val.r = v->v.color[0];
      val.g = v->v.color[1];
      val.b = v->v.color[2];
      vp->set_param_value(vp->instance, &val, index);
      break;
      }
    case BG_PARAMETER_POSITION:
      {
      f0r_param_position_t val;
      val.x = v->v.position[0];
      val.y = v->v.position[1];
      vp->set_param_value(vp->instance, &val, index);
      break;
      }
    default:
      break;
    }
  
  }

static void set_parameter_frei0r(void * data,
                                 const char * name,
                                 const gavl_value_t * val)
  {
  frei0r_t * vp = data;
  
  if(!name)
    return;
  
  if(vp->instance)
    set_parameter_instance(data, name, val);
  
  /*
   *  Save the value into the section, so we can pass this to the next
   *  instance (gmerlin filters survive format changes, f0r filters don't)
   */
  
  if(!vp->section)
    {
    vp->section = bg_cfg_section_create("bla");
    bg_cfg_section_set_from_params(vp->section, &vp->params);
    }

  gavl_dictionary_set(vp->section, name, val);
  
  }

#if 0
static void connect_input_port_frei0r(void *priv,
                                      bg_read_video_func_t func,
                                      void *data, int stream, int port)
  {
  frei0r_t * vp;
  vp = (frei0r_t *)priv;
  
  if(!port)
    {
    vp->read_func = func;
    vp->read_data = data;
    vp->read_stream = stream;
    }
  }

static void get_output_format_frei0r(void * priv,
                                     gavl_video_format_t * format)
  {
  frei0r_t * vp;
  vp = (frei0r_t *)priv;
  gavl_video_format_copy(format, &vp->format);
  }
#endif

static const gavl_pixelformat_t packed32_formats[] =
  {
    GAVL_RGB_32,
    GAVL_BGR_32,
    GAVL_RGBA_32,
    GAVL_YUVA_32,
    GAVL_PIXELFORMAT_NONE,
  };

#if 0
static void set_input_format_frei0r(void *priv,
                                    gavl_video_format_t *format, int port)
  {
  /* Set input format */
  frei0r_t * vp;
  vp = (frei0r_t *)priv;
  switch(vp->plugin_info.color_model)
    {
    case F0R_COLOR_MODEL_BGRA8888:
      vp->do_swap = 1;
      /* Fall through */
    case F0R_COLOR_MODEL_RGBA8888:
      format->pixelformat = GAVL_RGBA_32;
      break;
    case F0R_COLOR_MODEL_PACKED32:
      format->pixelformat = gavl_pixelformat_get_best(format->pixelformat,
                                                      packed32_formats,
                                                      NULL);
      break;
    }
  /*
   * Frei0r demands image sizes to be a multiple of 8.
   * We fake this by making a larger
   * frame
   */

  format->frame_width  = ((format->image_width+7)/8)*8;
  format->frame_height = ((format->image_height+7)/8)*8;

  gavl_video_format_copy(&vp->format, format);

  /* Fire up the plugin */
  
  vp->instance = vp->construct(vp->format.frame_width,
                                 vp->format.frame_height);

  /* Now, we can set parameters */

  if(vp->section)
    {
    bg_cfg_section_apply(vp->section,
                         vp->parameters,
                         set_parameter_instance, vp);

    }
  
  
  vp->in_frame = gavl_video_frame_create_nopad(&vp->format);
  if(vp->out_frame)
    {
    gavl_video_frame_destroy(vp->out_frame);
    vp->out_frame = NULL;
    }
  }

static int read_video_frei0r(void *priv, gavl_video_frame_t *frame, int stream)
  {
  frei0r_t * vp;
  double time;
  vp = priv;

  if(!vp->read_func(vp->read_data, vp->in_frame, vp->read_stream))
    return 0;

  time = gavl_time_to_seconds(gavl_time_unscale(vp->format.timescale,
                                                vp->in_frame->timestamp));
  
  if(frame->strides[0] == vp->format.frame_width * 4)
    vp->update(vp->instance, time,
               (const uint32_t*)vp->in_frame->planes[0],
               (uint32_t*)frame->planes[0]);
  else
    {
    if(!vp->out_frame)
      vp->out_frame = gavl_video_frame_create_nopad(&vp->format);
    vp->update(vp->instance, time,
               (const uint32_t*)vp->in_frame->planes[0],
               (uint32_t*)vp->out_frame->planes[0]);
    gavl_video_frame_copy(&vp->format, frame, vp->out_frame);
    
    }
  frame->timestamp = vp->in_frame->timestamp;
  frame->duration = vp->in_frame->duration;
  
  return 1;
  }
#endif

static gavl_source_status_t
read_func(void * priv, gavl_video_frame_t ** frame)
  {
  frei0r_t * vp;
  gavl_source_status_t st;
  gavl_video_frame_t * f = NULL;
  double time;
  
  vp = priv;
  if((st = gavl_video_source_read_frame(vp->in_src, &f)) != GAVL_SOURCE_OK)
    return st;

  time = gavl_time_to_seconds(gavl_time_unscale(vp->format.timescale,
                                                f->timestamp));

  vp->update(vp->instance, time,
             (const uint32_t*)f->planes[0],
             (uint32_t*)(*frame)->planes[0]);

  gavl_video_frame_copy_metadata(*frame, f);  
  return GAVL_SOURCE_OK;
  }

static gavl_video_source_t * connect_frei0r(void * priv,
                                            gavl_video_source_t * src,
                                            const gavl_video_options_t * opt)
  {
  frei0r_t * vp;
  vp = priv;
  
  vp->in_src = src;

  if(vp->out_src)
    gavl_video_source_destroy(vp->out_src);
  
  gavl_video_format_copy(&vp->format, 
                         gavl_video_source_get_src_format(vp->in_src));

  switch(vp->plugin_info.color_model)
    {
    case F0R_COLOR_MODEL_BGRA8888:
      vp->do_swap = 1;
      /* Fall through */
    case F0R_COLOR_MODEL_RGBA8888:
      vp->format.pixelformat = GAVL_RGBA_32;
      break;
    case F0R_COLOR_MODEL_PACKED32:
      vp->format.pixelformat =
        gavl_pixelformat_get_best(vp->format.pixelformat,
                                  packed32_formats,
                                  NULL);
      break;
    }
  /*
   * Frei0r demands image sizes to be a multiple of 8.
   * We fake this by making a larger
   * frame
   */

  vp->format.frame_width  = ((vp->format.image_width+7)/8)*8;
  vp->format.frame_height = ((vp->format.image_height+7)/8)*8;
  
  /* Fire up the plugin */
  
  vp->instance = vp->construct(vp->format.frame_width,
                               vp->format.frame_height);
  
  /* Now, we can set parameters */

  if(vp->section)
    {
    bg_cfg_section_apply_params(vp->section,
                                &vp->params,
                                set_parameter_instance, vp);
    }
  
  gavl_video_source_set_dst(vp->in_src, 0, &vp->format);
  
  vp->out_src = gavl_video_source_create_source(read_func,
                                                vp, 0,
                                                vp->in_src);
  return vp->out_src;
  }

static const gavl_dictionary_t * get_params_frei0r(void * priv)
  {
  frei0r_t * vp;
  vp = (frei0r_t *)priv;
  return &vp->params;
  }

int bg_frei0r_load(bg_plugin_handle_t * ret,
                   const bg_plugin_info_t * info)
  {
  bg_fv_plugin_t * vf;
  frei0r_t * priv;
  const gavl_dictionary_t * params;
  
  void (*get_plugin_info)(f0r_plugin_info_t *info);
  
  vf = calloc(1, sizeof(*vf));
  ret->plugin_nc = (bg_plugin_common_t*)vf;
  ret->plugin = ret->plugin_nc;

#if 0  
  vf->set_input_format = set_input_format_frei0r;
  vf->connect_input_port = connect_input_port_frei0r;
  vf->get_output_format = get_output_format_frei0r;
  vf->read_video = read_video_frei0r;
#else
  vf->connect = connect_frei0r;
#endif
  
  
  get_plugin_info = dlsym(ret->dll_handle, "f0r_get_plugin_info");
  if(!get_plugin_info)
    {
    gavl_log(GAVL_LOG_ERROR, LOG_DOMAIN,
           "Cannot load frei0r plugin: %s", dlerror());
    return 0;
    }

  priv = calloc(1,  sizeof(*priv));
  ret->priv = priv;
  
  get_plugin_info(&priv->plugin_info);

  if((params = bg_plugin_info_get_parameters(info)))
    {
    ret->plugin_nc->get_params = get_params_frei0r;
    ret->plugin_nc->set_parameter  = set_parameter_frei0r;
    gavl_dictionary_copy(&priv->params, params);
    }
  
  /* Get function pointers */
  priv->construct = dlsym(ret->dll_handle, "f0r_construct");
  if(!priv->construct)
    {
    gavl_log(GAVL_LOG_ERROR, LOG_DOMAIN, "Cannot load frei0r plugin: %s", dlerror());
    return 0;
    }
  priv->destruct  = dlsym(ret->dll_handle, "f0r_destruct");
  if(!priv->destruct)
    {
    gavl_log(GAVL_LOG_ERROR, LOG_DOMAIN, "Cannot load frei0r plugin: %s", dlerror());
    return 0;
    }
  priv->set_param_value  = dlsym(ret->dll_handle, "f0r_set_param_value");
  if(!priv->set_param_value)
    {
    gavl_log(GAVL_LOG_ERROR, LOG_DOMAIN, "Cannot load frei0r plugin: %s", dlerror());
    return 0;
    }
  priv->update  = dlsym(ret->dll_handle, "f0r_update");
  if(!priv->update)
    {
    gavl_log(GAVL_LOG_ERROR, LOG_DOMAIN, "Cannot load frei0r plugin: %s", dlerror());
    return 0;
    }
  
  return 1;
  }

void bg_frei0r_unload(bg_plugin_handle_t * h)
  {
  frei0r_t * vp;
  vp = (frei0r_t *)h->priv;
  if(vp->instance)
    vp->destruct(vp->instance);
  if(vp->in_frame)
    gavl_video_frame_destroy(vp->in_frame);
  if(vp->out_frame)
    gavl_video_frame_destroy(vp->out_frame);
  if(vp->out_src)
    gavl_video_source_destroy(vp->out_src);

  gavl_dictionary_free(&vp->params);
  
  free(vp);
  }


