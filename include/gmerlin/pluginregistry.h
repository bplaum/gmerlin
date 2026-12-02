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



#ifndef BG_PLUGINREGISTRY_H_INCLUDED
#define BG_PLUGINREGISTRY_H_INCLUDED

/* Plugin registry */
#include <pthread.h>

#include <gmerlin/plugin.h>
#include <gmerlin/cfg_registry.h>
#include <gmerlin/cfgctx.h>

/** \defgroup plugin_registry Plugin registry
 *  \brief Database of all installed plugins
 *
 *  The plugin registry keeps informations about all installed plugins.
 *  Furthermore, it manages default plugins and some other settings.
 *  Available plugins are cached in the file $HOME/.gmerlin/plugins.xml,
 *  which is used by all applications. Application specific data are
 *  stored in a \ref bg_cfg_section_t.
 *
 *  It allows you to search for plugins according to certain criteria.
 *  You get detailed information about plugins in \ref bg_plugin_info_t
 *  structs.
 */

/** \ingroup plugin_registry
 *  \brief URL variables handled by the registry
 */

#define BG_URL_VAR_PLUGIN  "plugin"     // Force usage of a plugin

#define BG_INPUT_FLAG_PREFER_EDL          (1<<0)
#define BG_INPUT_FLAG_SELECT_TRACK        (1<<2)
#define BG_INPUT_FLAG_GET_FORMAT          (1<<3)

#define BG_IMGLIST_EXT      "imglist"
#define BG_IMGLIST_MIMETYPE "video/x-gmerlin-imglist"

#define BG_PLUGIN_CONFIG        "pluginconfig"
#define BG_PLUGIN_CONFIG_PLUGIN "plugin"

#define BG_EMBEDDED_COVER_SCHEME "embedded-cover"

void
bg_track_set_current_location(gavl_dictionary_t * dict, const char * location);

void
bg_track_set_uri_vars(gavl_dictionary_t * dict, const gavl_dictionary_t * uri_vars);

const char *
bg_track_get_current_location(const gavl_dictionary_t * dict);


const gavl_dictionary_t * 
bg_track_get_uri_vars(const gavl_dictionary_t * dict);




/** \ingroup plugin_registry
 *  \brief Identifiers for plugin APIs
 */

typedef enum
  {
    BG_PLUGIN_API_GMERLIN = 0, //!< Always 0 so native plugins can leave this empty
    BG_PLUGIN_API_LADSPA,      //!< Ladspa API
    BG_PLUGIN_API_LV,          //!< Libvisual
    BG_PLUGIN_API_FREI0R,      //!< frei0r
  } bg_plugin_api_t;

/** \ingroup plugin_registry
 *  \brief Typedef for plugin info
 */

typedef struct bg_plugin_info_s  bg_plugin_info_t;

/** \ingroup plugin_registry
 *  \brief Information about a plugin
 */

#define BG_PLUGIN_GETTEXT_DOMAIN    "gettext_domain"
#define BG_PLUGIN_GETTEXT_DIRECTORY "gettext_directory"
#define BG_PLUGIN_CMPNAME           "cmpname"
#define BG_PLUGIN_API               "api"

#define BG_PLUGIN_MIMETYPES         "mimetypes"
#define BG_PLUGIN_EXTENSIONS        "extensions"
#define BG_PLUGIN_PROTOCOLS         "protocols"
#define BG_PLUGIN_COMPRESSIONS      "compressions"
#define BG_PLUGIN_CODEC_TAGS        "codectags"

#define BG_PLUGIN_MAX_AUDIO_STREAMS   "max_astreams"
#define BG_PLUGIN_MAX_VIDEO_STREAMS   "max_vstreams"
#define BG_PLUGIN_MAX_TEXT_STREAMS    "max_tstreams"
#define BG_PLUGIN_MAX_OVERLAY_STREAMS "max_ostreams"

#define BG_PLUGIN_MIN_AUDIO_STREAMS   "min_astreams"
#define BG_PLUGIN_MIN_VIDEO_STREAMS   "min_vstreams"
#define BG_PLUGIN_MIN_TEXT_STREAMS    "min_tstreams"
#define BG_PLUGIN_MIN_OVERLAY_STREAMS "min_ostreams"

#define BG_PLUGIN_PARAMS              "params"
#define BG_PLUGIN_AUDIO_PARAMS        "audio_params"
#define BG_PLUGIN_VIDEO_PARAMS        "video_params"
#define BG_PLUGIN_TEXT_PARAMS         "text_params"
#define BG_PLUGIN_OVERLAY_PARAMS      "overlay_params"

#define BG_PLUGIN_MODULE_FILENAME     GAVL_META_URI
#define BG_PLUGIN_MODULE_MTIME        GAVL_META_MTIME
#define BG_PLUGIN_INDEX               GAVL_META_IDX
#define BG_PLUGIN_TYPE                "type"
#define BG_PLUGIN_FLAGS               "flags"
#define BG_PLUGIN_API                 "api"
#define BG_PLUGIN_PRIORITY            "priority"


int bg_plugin_info_get_max_audio_streams(const bg_plugin_info_t * inf);
int bg_plugin_info_get_max_video_streams(const bg_plugin_info_t * inf);
int bg_plugin_info_get_max_text_streams(const bg_plugin_info_t * inf);
int bg_plugin_info_get_max_overlay_streams(const bg_plugin_info_t * inf);

void bg_plugin_info_set_max_audio_streams(bg_plugin_info_t * inf, int i);
void bg_plugin_info_set_max_video_streams(bg_plugin_info_t * inf, int i);
void bg_plugin_info_set_max_text_streams(bg_plugin_info_t * inf, int i);
void bg_plugin_info_set_max_overlay_streams(bg_plugin_info_t * inf, int i);

int bg_plugin_info_get_min_audio_streams(const bg_plugin_info_t * inf);
int bg_plugin_info_get_min_video_streams(const bg_plugin_info_t * inf);
int bg_plugin_info_get_min_text_streams(const bg_plugin_info_t * inf);
int bg_plugin_info_get_min_overlay_streams(const bg_plugin_info_t * inf);

void bg_plugin_info_set_min_audio_streams(bg_plugin_info_t * inf, int i);
void bg_plugin_info_set_min_video_streams(bg_plugin_info_t * inf, int i);
void bg_plugin_info_set_min_text_streams(bg_plugin_info_t * inf, int i);
void bg_plugin_info_set_min_overlay_streams(bg_plugin_info_t * inf, int i);

int64_t bg_plugin_info_get_module_mtime(const bg_plugin_info_t * inf);

int bg_plugin_info_get_index(const bg_plugin_info_t * inf);
int bg_plugin_info_get_api(const bg_plugin_info_t * inf);
int bg_plugin_info_get_type(const bg_plugin_info_t * inf);
int bg_plugin_info_get_flags(const bg_plugin_info_t * inf);
int bg_plugin_info_get_priority(const bg_plugin_info_t * inf);

#define bg_plugin_info_set_index(inf, idx)                          \
  gavl_dictionary_set_int(&inf->dict, BG_PLUGIN_INDEX, idx)

#define bg_plugin_info_set_api(inf, i)              \
  gavl_dictionary_set_int(&inf->dict, BG_PLUGIN_API, i)

#define bg_plugin_info_set_type(inf, i)                  \
  gavl_dictionary_set_int(&inf->dict, BG_PLUGIN_TYPE, i)

#define bg_plugin_info_set_flags(inf, i)                  \
  gavl_dictionary_set_int(&inf->dict, BG_PLUGIN_FLAGS, i)

#define bg_plugin_info_set_priority(inf, i)                        \
  gavl_dictionary_set_int(&inf->dict, BG_PLUGIN_PRIORITY, i)

#define bg_plugin_info_get_gettext_domain(inf) \
  gavl_dictionary_get_string(&inf->dict, BG_PLUGIN_GETTEXT_DOMAIN)

#define bg_plugin_info_get_gettext_directory(inf) \
  gavl_dictionary_get_string(&inf->dict, BG_PLUGIN_GETTEXT_DIRECTORY)

#define bg_plugin_info_get_name(inf) \
  gavl_dictionary_get_string(&inf->dict, GAVL_META_NAME)

#define bg_plugin_info_get_long_name(inf) \
  gavl_dictionary_get_string(&inf->dict, GAVL_META_LABEL)

#define bg_plugin_info_get_module_filename(inf) \
  gavl_dictionary_get_string(&inf->dict, BG_PLUGIN_MODULE_FILENAME)


#define bg_plugin_info_get_description(inf) \
  gavl_dictionary_get_string(&inf->dict, GAVL_META_DESCRIPTION)

#define bg_plugin_info_get_mimetypes(inf)  \
  gavl_dictionary_get_array(&inf->dict, BG_PLUGIN_MIMETYPES)

#define bg_plugin_info_get_extensions(inf)                        \
  gavl_dictionary_get_array(&inf->dict, BG_PLUGIN_EXTENSIONS)

#define bg_plugin_info_get_protocols(inf)                      \
  gavl_dictionary_get_array(&inf->dict, BG_PLUGIN_PROTOCOLS)

#define bg_plugin_info_get_compressions(inf)                       \
  gavl_dictionary_get_array(&inf->dict, BG_PLUGIN_COMPRESSIONS)

#define bg_plugin_info_get_codec_tags(inf)                    \
  gavl_dictionary_get_array(&inf->dict, BG_PLUGIN_CODEC_TAGS)

/* */

#define bg_plugin_info_set_gettext_domain(inf,s)                        \
  gavl_dictionary_set_string(&inf->dict, BG_PLUGIN_GETTEXT_DOMAIN, s)

#define bg_plugin_info_set_gettext_directory(inf,s) \
  gavl_dictionary_set_string(&inf->dict, BG_PLUGIN_GETTEXT_DIRECTORY,s)

#define bg_plugin_info_set_name(inf,s) \
  gavl_dictionary_set_string(&inf->dict, GAVL_META_NAME, s)

#define bg_plugin_info_set_long_name(inf,s) \
  gavl_dictionary_set_string(&inf->dict, GAVL_META_LABEL, s)

#define bg_plugin_info_set_description(inf,s) \
  gavl_dictionary_set_string(&inf->dict, GAVL_META_DESCRIPTION, s)

#define bg_plugin_info_set_description_nocopy(inf,s)                           \
  gavl_dictionary_set_string_nocopy(&inf->dict, GAVL_META_DESCRIPTION, s)

#define bg_plugin_info_get_mimetypes_nc(inf)  \
  gavl_dictionary_get_array_create(&inf->dict, BG_PLUGIN_MIMETYPES)

#define bg_plugin_info_get_extensions_nc(inf)                               \
  gavl_dictionary_get_array_create(&inf->dict, BG_PLUGIN_EXTENSIONS)

#define bg_plugin_info_get_protocols_nc(inf)                              \
  gavl_dictionary_get_array_create(&inf->dict, BG_PLUGIN_PROTOCOLS)

#define bg_plugin_info_get_compressions_nc(inf)                               \
  gavl_dictionary_get_array_create(&inf->dict, BG_PLUGIN_COMPRESSIONS)

#define bg_plugin_info_get_codec_tags_nc(inf)                            \
  gavl_dictionary_get_array_create(&inf->dict, BG_PLUGIN_CODEC_TAGS)

#define bg_plugin_info_set_module_filename(inf,s) \
  gavl_dictionary_set_string(&inf->dict, BG_PLUGIN_MODULE_FILENAME, s)

#define bg_plugin_info_set_module_mtime(inf,t)                       \
  gavl_dictionary_set_long(&inf->dict, BG_PLUGIN_MODULE_MTIME, t)


#define bg_plugin_info_get_parameters(inf)                              \
  gavl_dictionary_get_dictionary(&inf->dict, BG_PLUGIN_PARAMS)

#define bg_plugin_info_get_audio_parameters(inf)                      \
  gavl_dictionary_get_dictionary(&inf->dict, BG_PLUGIN_AUDIO_PARAMS)

#define bg_plugin_info_get_video_parameters(inf)                        \
  gavl_dictionary_get_dictionary(&inf->dict, BG_PLUGIN_VIDEO_PARAMS)

#define bg_plugin_info_get_text_parameters(inf)                        \
  gavl_dictionary_get_dictionary(&inf->dict, BG_PLUGIN_TEXT_PARAMS)

#define bg_plugin_info_get_overlay_parameters(inf)                         \
  gavl_dictionary_get_dictionary(&inf->dict, BG_PLUGIN_OVERLAY_PARAMS)

#define bg_plugin_info_get_parameters_nc(inf)                      \
  gavl_dictionary_get_dictionary_create(&inf->dict, BG_PLUGIN_PARAMS)

#define bg_plugin_info_get_audio_parameters_nc(inf)                      \
  gavl_dictionary_get_dictionary_create(&inf->dict, BG_PLUGIN_AUDIO_PARAMS)

#define bg_plugin_info_get_video_parameters_nc(inf)                        \
  gavl_dictionary_get_dictionary_create(&inf->dict, BG_PLUGIN_VIDEO_PARAMS)

#define bg_plugin_info_get_text_parameters_nc(inf)                        \
  gavl_dictionary_get_dictionary_create(&inf->dict, BG_PLUGIN_TEXT_PARAMS)

#define bg_plugin_info_get_overlay_parameters_nc(inf)                         \
  gavl_dictionary_get_dictionary_create(&inf->dict, BG_PLUGIN_OVERLAY_PARAMS)


struct bg_plugin_info_s
  {
  gavl_dictionary_t dict;
  bg_plugin_info_t * next; //!< Used for chaining, never touch this
  };


const char * bg_plugin_type_to_string(bg_plugin_type_t type);
bg_plugin_type_t bg_plugin_type_from_string(const char * name);


/** \ingroup plugin_registry
 *  \brief Opaque handle for a plugin registry
 *
 *  You don't want to know, what's inside here.
 */

typedef struct bg_plugin_registry_s bg_plugin_registry_t;

/** \ingroup plugin_registry
 *  \brief Typedef for plugin handle
 */

typedef struct bg_plugin_handle_s bg_plugin_handle_t;

/** \ingroup plugin_registry
 *  \brief Handle of a loaded plugin
 *
 *  When you load a plugin, the shared module will be loaded. Then, the
 *  create method of the plugin is called. The pointer obtained from the create method
 *  is stored in the priv member of the returned handle.
 */

struct bg_plugin_handle_s
  {
  /* Private members, should not be accessed! */
    
  void * dll_handle; //!< dll_handle (don't touch)
  pthread_mutex_t mutex; //!< dll_handle (don't touch, use \ref bg_plugin_lock and \ref bg_plugin_unlock)
  int refcount;          //!< Reference counter (don't touch, use \ref bg_plugin_ref and \ref bg_plugin_unref)
  
  /* These are for use by applications */
  
  const bg_plugin_common_t * plugin; //!< Common structure, cast this to the derived type (e.g. \ref bg_input_plugin_t).
  bg_plugin_common_t * plugin_nc; //!< Used for dynamic allocation. Never touch this.
  const bg_plugin_info_t * info; //!< Info about this plugin
  void * priv; //!< Private handle, passed as the first argument to most plugin functions

  //  char * location; //!< Applications can save the argument of an open call here

  gavl_dictionary_t state;
  
  bg_controllable_t * ctrl_plugin; // From the plugin
  bg_control_t control;          // Internally used
  
  bg_controllable_t ctrl_ext;    // For external use

  bg_media_source_t * src;
  };

/*
 *  pluginregistry.c
 */

/** \ingroup plugin_registry
 * \brief Create a plugin registry
 * \param section A configuration section
 *
 *  The configuration section will be owned exclusively
 *  by the plugin registry, applications should not touch it.
 */

void
bg_plugin_registry_create_1(gavl_dictionary_t * section);

/** \ingroup plugin_registry
 * \brief Create a plugin registry with options
 * \param section A configuration section
 * \param opt The options structure
 *
 *  The configuration section will be owned exclusively
 *  by the plugin registry, applications should not touch it.
 */

// void
// bg_plugin_registry_create_with_options(gavl_dictionary_t * section,
//                                       const bg_plugin_registry_options_t * opt);


/** \ingroup plugin_registry
 * \brief Destroy a plugin registry
 * \param reg A plugin registry
 */

void bg_plugin_registry_destroy_1(bg_plugin_registry_t * reg);

/** \ingroup plugin_registry
 *  \brief Count plugins
 *  \param reg A plugin registry
 *  \param type_mask Mask of all types you want to have
 *  \param flag_mask Mask of all flags you want to have
 *  \returns Number of available plugins matching type_mask and flag_mask
 */

int bg_get_num_plugins(uint32_t type_mask, uint32_t flag_mask);

/** \ingroup plugin_registry
 *  \brief Find a plugin by index
 *  \param reg A plugin registry
 *  \param index Index
 *  \param type_mask Mask of all types you want to have
 *  \param flag_mask Mask of all flags you want to have
 *  \returns A plugin info or NULL
 *
 *  This function should be called after
 *  \ref bg_plugin_registry_get_num_plugins to get a particular plugin
 */

const bg_plugin_info_t *
bg_plugin_find_by_index(int index,
                        uint32_t type_mask, uint32_t flag_mask);

int
bg_plugin_get_index(const char * name,
                    uint32_t type_mask, uint32_t flag_mask);


/** \ingroup plugin_registry
 *  \brief Find a plugin by it's unique short name
 *  \param reg A plugin registry
 *  \param name The name
 *  \returns A plugin info or NULL
 */

const bg_plugin_info_t *
bg_plugin_find_by_name(const char * name);

/** \ingroup plugin_registry
 *  \brief Find a plugin by the file extension
 *  \param reg A plugin registry
 *  \param filename The file, whose extension should match
 *  \param type_mask Mask of plugin types to be returned
 *  \returns A plugin info or NULL
 *
 *  This function returns the first plugin matching type_mask,
 *  whose extensions match filename.
 */
const bg_plugin_info_t *
bg_plugin_find_by_filename(const char * filename, int type_mask);

/** \ingroup plugin_registry
 *  \brief Find a plugin by the mime type
 *  \param reg A plugin registry
 *  \param mimetype Mimetype
 *  \param type_mask Mask of plugin types to be returned
 *  \returns A plugin info or NULL
 *
 *  This function returns the first plugin matching type_mask,
 *  whose mimetypes match the given mimetype.
 */
const bg_plugin_info_t *
bg_plugin_find_by_mimetype(const char * mimetype, int type_mask);



/** \ingroup plugin_registry
 *  \brief Find a plugin by the compression ID
 *  \param reg A plugin registry
 *  \param typemask Mask of plugin types to be returned
 *  \param flagmask Mask of plugin flags to be returned
 *  \returns A plugin info or NULL
 */

const bg_plugin_info_t *
bg_plugin_find_by_compression(gavl_codec_id_t id,
                              uint32_t codec_tag,
                              int typemask);


/** \ingroup plugin_registry
 *  \brief Find an input plugin for a network protocol
 *  \param reg A plugin registry
 *  \param protocol The network protocol (e.g. http)
 *  \returns A plugin info or NULL
 */
const bg_plugin_info_t *
bg_plugin_find_by_protocol(const char * protocol, int type_mask);


/* Another method: Return long names as strings (NULL terminated) */



/*  Finally a version for finding/loading plugins */

/*
 *  info can be NULL
 *  If ret is non NULL before the call, the plugin will be unrefed
 *
 *  Return values are 0 for error, 1 on success
 *
 *  The following URL variables are supported:
 *
 *  track=n (starting with 1): Select specified track
 *  edl=[1|0]: Load EDL instead of raw file if both is available
 *
 *  Planned:
 *  seek=2.0
 *  seek=30%
 *  
 */

/** \ingroup plugin_registry
 *  \brief Load and open an input plugin
 *  \param reg A plugin registry
 *  \param location Filename or URL
 *  \param info Plugin to use (can be NULL for autodetection)
 *  \param ret Will return the plugin handle.
 *  \param callbacks Input callbacks (only for authentication)
 *  \returns 1 on success, 0 on error.
 *
 *  This is a convenience function to load an input file. If info is
 *  NULL, the plugin will be autodetected. The handle is stored in ret.
 *  If ret is non-null before the call, the old plugin will be unrefed.
 *
 */

bg_plugin_handle_t * bg_input_plugin_load(const char * location, const gavl_dictionary_t * cfg);

/** \ingroup plugin_registry
 *  \brief Load and open an input plugin with URL redirection
 *  \param reg A plugin registry
 *  \param location Filename or URL
 *  \param info Plugin to use (can be NULL for autodetection)
 *  \param ret Will return the plugin handle.
 *  \param callbacks Input callbacks (only for authentication)
 *  \param track Track index (might get changed for redirectors)
 *  \returns 1 on success, 0 on error.
 *
 *  Like \ref bg_input_plugin_load but additionally:
 *
 *  - Does URL redirection e.g. for m3u or pls files
 *  - Selects the proper track (the first or according to the "track" url variable)
 *
 */

bg_plugin_handle_t * bg_input_plugin_load_full(const char * location, const gavl_dictionary_t * cfg);

/** \ingroup plugin_registry
 *  \brief Load and open an edl decoder
 *  \param reg A plugin registry
 *  \param edl The edl to open
 *  \param info Plugin to use (can be NULL for autodetection)
 *  \param ret Will return the plugin handle.
 *  \param callbacks Input callbacks (only for authentication)
 *  \returns 1 on success, 0 on error.
 *
 *  This is a convenience function to load an input file. If info is
 *  NULL, the plugin will be autodetected. The handle is stored in ret.
 *  If ret is non-null before the call, the old plugin will be unrefed.
 */


bg_plugin_handle_t * bg_input_plugin_load_edl(const gavl_dictionary_t * edl);
bg_plugin_handle_t * bg_input_plugin_load_multi(const gavl_dictionary_t * track, bg_plugin_handle_t * h);

bg_plugin_handle_t * bg_input_plugin_load_mux(const gavl_array_t * arr, const gavl_dictionary_t * cfg);

bg_plugin_handle_t * bg_output_plugin_load(const char * sink_uri, int type);



/*
 *  Load a track with the global plugin registry
 *  Handles:
 *
 *  - Multipart movies (GAVL_META_PARTS)
 *  - Multivariant streams (GAVL_META_VARIANTS)
 *  - Redirectors (GAVL_MEDIA_CLASS_LOCATION)
 *  - Devices
 *  ...
 *  variant is the index of the multivariant (multi bitrate-) streams.
 *  0 means first, with highest quality. Increase value after playback
 *  failed
 *  due to slow system or network.
 */

bg_plugin_handle_t *  bg_load_track(const gavl_dictionary_t * track,
                                    int variant, int * num_variants);

void bg_tracks_resolve_locations(const gavl_value_t * src, gavl_array_t * dst, int flags);

/** \ingroup plugin_registry
 *  \brief Set a parameter info for selecting and configuring plugins
 *  \param type_mask Mask of all returned types
 *  \param flag_mask Mask of all returned flags
 *  \param ret Where the parameter info will be copied
 *
 */

void bg_plugin_registry_set_parameter_info(uint32_t type_mask,
                                           uint32_t flag_mask,
                                           gavl_dictionary_t * ret);

/** \ingroup plugin_registry
 *  \brief Load an image
 *  \param reg A plugin registry
 *  \param filename Image filename
 *  \param format Returns format of the image
 *  \param m Returns metadata
 *  \returns The frame, which contains the image
 *
 *  Use gavl_video_frame_destroy to free the
 *  return value
 */

gavl_video_frame_t * bg_plugin_registry_load_image(const char * filename,
                                                   gavl_video_format_t * format,
                                                   gavl_dictionary_t * m);

gavl_video_frame_t *
bg_plugin_registry_load_image_convert(const char * filename,
                                      const gavl_video_format_t * format,
                                      gavl_dictionary_t * m);


gavl_video_frame_t * 
bg_plugin_registry_load_cover(gavl_video_format_t * fmt,
                              const gavl_dictionary_t * track);

gavl_video_frame_t * 
bg_plugin_registry_load_cover_full(gavl_video_format_t * fmt,
                                   const gavl_dictionary_t * track,
                                   int max_width, int max_height,
                                   gavl_pixelformat_t pfmt, int shrink);

gavl_video_frame_t * 
bg_plugin_registry_load_cover_cnv(const gavl_video_format_t * fmt,
                                  const gavl_dictionary_t * track);


void bg_plugin_registry_get_container_data(gavl_dictionary_t * container,
                                           const gavl_dictionary_t * child);
int
bg_plugin_registry_extract_embedded_cover(const char * uri,
                                          gavl_buffer_t * buf,
                                          gavl_dictionary_t * dict);


/* Same as above for writing. Does implicit pixelformat conversion */

/** \ingroup plugin_registry
 *  \brief Save an image
 *  \param reg A plugin registry
 *  \param filename Image filename
 *  \param frame The frame, which contains the image
 *  \param format Returns format of the image
 *  \param m Metadata
 */

void
bg_plugin_registry_save_image(const char * filename,
                              gavl_video_frame_t * frame,
                              const gavl_video_format_t * format,
                              const gavl_dictionary_t * m);


/** \brief Make a thumbnail of a video frame
 *  \param plugin_reg Plugin registry
 *  \param in_frame Input frame
 *  \param input_format Format of the input frame
 *  \param max_width Maximum width
 *  \param max_height Maximum height
 *  \param out_file_base Output filename without extension
 *  \param mimetype Mimetype of the output file
 *  \returns The filename of the generated thumbnail (to be freed by the caller) or NULL
 */

char * bg_make_thumbnail(gavl_video_frame_t * in_frame,
                         const gavl_video_format_t * input_format,
                         int * max_width, int * max_height,
                         const char * out_file_base,
                         const char * mimetype,
                         const gavl_dictionary_t * m);


/*
 *  These are the actual loading/unloading functions
 *  (loader.c)
 */

/* Load a plugin and return handle with reference count of 1 */

/** \ingroup plugin_registry
 *  \brief Load a plugin
 *  \param info The plugin info
 *  \returns The handle
 *
 *  Load a plugin and return handle with reference count of 1
 */

bg_plugin_handle_t * bg_plugin_load(const bg_plugin_info_t * info);

/** \ingroup plugin_registry
 *  \brief Load a plugin and apply custom options
 *  \param reg A plugin registry
 *  \param dict A dictionary conatining the name (BG_CFG_TAG_NAME) and options
 *  \returns The handle
 * 
 *  Load a plugin and return handle with reference count of 1
 */

bg_plugin_handle_t * bg_plugin_load_with_options(const gavl_dictionary_t * dict);

/** \ingroup plugin_registry
 *  \brief Lock a plugin
 *  \param h A plugin handle
 */
void bg_plugin_lock(void * h);

/** \ingroup plugin_registry
 *  \brief Unlock a plugin
 *  \param h A plugin handle
 */
void bg_plugin_unlock(void * h);

/* Reference counting for input plugins */

/** \ingroup plugin_registry
 *  \brief Increase the reference count
 *  \param h A plugin handle
 */
void bg_plugin_ref(bg_plugin_handle_t * h);

/* Plugin will be unloaded when refcount is zero */

/** \ingroup plugin_registry
 *  \brief Decrease the reference count
 *  \param h A plugin handle
 *
 *  If the reference count gets zero, the plugin will
 *  be destroyed
 */
void bg_plugin_unref(bg_plugin_handle_t * h);

/** \ingroup plugin_registry
 *  \brief Decrease the reference count without locking
 *  \param h A plugin handle
 *
 *  Use this *only* if you know for sure, that the plugin is
 *  already locked and no other thread waits for the plugin to
 *  be unlocked.
 *  If the reference count gets zero, the plugin will
 *  be destroyed
 */

void bg_plugin_unref_nolock(bg_plugin_handle_t * h);

/** \ingroup plugin_registry
 *  \brief Create a plugin info from a plugin
 *  \param plugin A plugin
 *  \returns A newly allocated plugin info
 *
 *  This is used by internal plugins only.
 */

bg_plugin_info_t * bg_plugin_info_create(const bg_plugin_common_t * plugin);

/** \ingroup plugin_registry
 *  \brief Create an empty plugin handle
 *  \returns A newly allocated plugin handle
 *
 *  Use this function only if you create a plugin handle outside a plugin
 *  registry. Free the returned info with \ref bg_plugin_unref
 */

bg_plugin_handle_t * bg_plugin_handle_create(void);


/** \ingroup plugin_registry
 *  \brief Save the metadata to an xml file
 */

int bg_input_plugin_set_track(bg_plugin_handle_t * h, int track);
int bg_input_plugin_get_track(bg_plugin_handle_t * h);

void bg_input_plugin_seek(bg_plugin_handle_t * h, int64_t time, int scale);
void bg_input_plugin_seek_percentage(bg_plugin_handle_t * h, double percentage);

void bg_input_plugin_start(bg_plugin_handle_t * h);

void bg_input_plugin_pause(bg_plugin_handle_t * h);
void bg_input_plugin_resume(bg_plugin_handle_t * h);

void bg_input_plugin_set_audio_buffer_formats(bg_plugin_handle_t * h, 
                                              const gavl_array_t * arr);
void bg_input_plugin_set_video_buffer_formats(bg_plugin_handle_t * h, 
                                              const gavl_array_t * arr);

gavl_audio_source_t * bg_input_plugin_get_audio_source(bg_plugin_handle_t * h, int stream);
gavl_video_source_t * bg_input_plugin_get_video_source(bg_plugin_handle_t * h, int stream);

gavl_packet_source_t * bg_input_plugin_get_audio_packet_source(bg_plugin_handle_t * h, int stream);
gavl_packet_source_t * bg_input_plugin_get_video_packet_source(bg_plugin_handle_t * h, int stream);

gavl_packet_source_t * bg_input_plugin_get_overlay_packet_source(bg_plugin_handle_t * h, int stream);
gavl_video_source_t * bg_input_plugin_get_overlay_source(bg_plugin_handle_t * h, int stream);
  
gavl_packet_source_t * bg_input_plugin_get_text_source(bg_plugin_handle_t * h, int stream);

bg_msg_hub_t * bg_input_plugin_get_msg_hub_by_id(bg_plugin_handle_t * h, int id);



const gavl_dictionary_t * bg_input_plugin_get_edl(bg_plugin_handle_t * h);

gavl_dictionary_t * bg_input_plugin_get_media_info(bg_plugin_handle_t * h);



int bg_input_plugin_get_num_tracks(bg_plugin_handle_t * h);
gavl_dictionary_t * bg_input_plugin_get_track_info(bg_plugin_handle_t * h, int idx);

const gavl_dictionary_t * bg_plugin_registry_get_src(const gavl_dictionary_t * track,
                                                     int * idx_p);

void bg_plugin_registry_set_state(gavl_dictionary_t * state);

gavl_dictionary_t * bg_plugin_registry_load_media_info(const char * location,
                                                       int flags);

int bg_plugin_registry_probe_image(const char * filename,
                                   gavl_video_format_t * format,
                                   gavl_dictionary_t * m, bg_plugin_handle_t ** h);

int bg_plugin_handle_set_state(bg_plugin_handle_t * h, const char * ctx, const char * name, const gavl_value_t * val);

void bg_plugin_handle_connect_control(bg_plugin_handle_t * ret);

int bg_file_is_blacklisted(const char * url);

/* Shortcuts */

void bg_ov_plugin_set_fullscreen(bg_plugin_handle_t * h, int fs);
void bg_ov_plugin_set_visible(bg_plugin_handle_t * h, int visible);
void bg_ov_plugin_set_window_title(bg_plugin_handle_t * h, const char * window_title);
void bg_ov_plugin_set_paused(bg_plugin_handle_t * h, int paused);


const gavl_array_t * bg_plugin_registry_get_input_mimetypes(void);

const gavl_array_t * bg_plugin_registry_get_input_protocols(void);

const gavl_array_t * bg_plugin_registry_get_input_extensions(void);
const gavl_array_t * bg_plugin_registry_get_image_extensions(void);


int bg_track_is_multitrack_sibling(const gavl_dictionary_t * cur,
                                   const gavl_dictionary_t * next,
                                   int * next_idx);

void bg_track_find_subtitles(gavl_dictionary_t * track);

extern bg_plugin_registry_t * bg_plugin_reg;

void bg_plugins_init(void);
void bg_plugins_cleanup(void);

/* New interface for commandline programs */

void bg_plugin_registry_list_input(void * data, int * argc,
                                   char *** _argv, int arg);


void bg_plugin_registry_list_fa(void * data, int * argc,
                                char *** _argv, int arg);

void bg_plugin_registry_list_fv(void * data, int * argc,
                                char *** _argv, int arg);

void bg_plugin_registry_list_fe_renderer(void * data, int * argc,
                                         char *** _argv, int arg);
void bg_plugin_registry_list_fe_mdb(void * data, int * argc,
                                    char *** _argv, int arg);


void bg_plugin_registry_list_vis(void * data, int * argc,
                                         char *** _argv, int arg);

void bg_plugin_registry_list_enc(void * data, int * argc,
                                 char *** _argv, int arg);

void bg_plugin_registry_list_plugin_parameters(void * data, int * argc,
                                               char *** _argv, int arg);

void bg_plugin_registry_list_plugins(bg_plugin_type_t type, int flags);

/* Options for choosing plugins from the commandline */

void bg_plugin_registry_opt_ip(void * data, int * argc,
                               char *** _argv, int arg);

void bg_plugin_registry_opt_oa(void * data, int * argc,
                               char *** _argv, int arg);

void bg_plugin_registry_opt_ov(void * data, int * argc,
                               char *** _argv, int arg);

void bg_plugin_registry_opt_fa(void * data, int * argc,
                               char *** _argv, int arg);

void bg_plugin_registry_opt_fv(void * data, int * argc,
                               char *** _argv, int arg);

void bg_plugin_registry_opt_vis(void * data, int * argc,
                                char *** _argv, int arg);



/* Store plugin options globally */
const gavl_value_t * bg_plugin_config_get(bg_plugin_type_t type);
void bg_plugin_config_set(bg_plugin_type_t type, const gavl_value_t *);


/* Parse a string of the format

  plugin[?param1=val1[&param2=val2]]

  and store it in the dictionary. The plugin name will be stored under the tag
  BG_CFG_TAG_NAME
    
  
*/

int bg_plugin_config_parse_single(gavl_dictionary_t * dict,
                                  const char * string);

/* Parse a string of the format

  plugin1[?param1=val1[&param2=val2]][$plugin2[?param1=val1[&param2=val2]]]

  and store the resulting dictionaries in an array
  
*/


#define BG_PLUGIN_OPT_INPUT \
  { \
  .arg =         "-ip", \
  .help_arg    = TRS("plugin?opt1=val&opt2=val .."), \
  .help_string = TRS("Use a specific input plugin with options for opening media sources." \
                     "Use -list-input to list available plugins " \
                     "and -list-plugin-parameters <plugin> to list all supported options"), \
  .callback =    bg_plugin_registry_opt_ip, \
  }

#define BG_PLUGIN_OPT_LIST_INPUT \
  { \
  .arg =         "-list-input", \
  .help_string = TRS("List the names of the installed input plugins"), \
  .callback =    bg_plugin_registry_list_input, \
  }


#define BG_PLUGIN_OPT_LIST_FA \
  { \
  .arg =         "-list-fa", \
  .help_string = TRS("List the names of the installed audio filter plugins"), \
  .callback =    bg_plugin_registry_list_fa, \
  }

#define BG_PLUGIN_OPT_LIST_FV              \
  { \
  .arg =         "-list-fv", \
  .help_string = TRS("List the names of the installed video filter plugins"), \
  .callback =    bg_plugin_registry_list_fv, \
  }

#define BG_PLUGIN_OPT_LIST_VIS \
  { \
  .arg =         "-list-vis", \
  .help_string = TRS("List the names of the installed visualization plugins"), \
  .callback =    bg_plugin_registry_list_vis, \
  }

#define BG_PLUGIN_OPT_LIST_ENC                  \
  { \
  .arg =         "-list-enc", \
  .help_string = TRS("List the names of the installed encoder plugins"), \
  .callback =    bg_plugin_registry_list_enc, \
  }

#define BG_PLUGIN_OPT_LIST_OPTIONS      \
  { \
  .arg =         "-list-plugin-parameters", \
  .help_arg    = "plugin", \
  .help_string = TRS("List the parameters supported by the plugin"),  \
  .callback =    bg_plugin_registry_list_plugin_parameters, \
  }

/* Options for choosing plugins */

#define BG_PLUGIN_OPT_OA      \
  { \
  .arg =         "-oa", \
    .help_arg    = "protocol://host/path[?param1=val1[&param2=val2...]]",             \
  .help_string = TRS("Set audio output plugin. Use -list-oa to list available sinks "\
                     "and -list-plugin-parameters <plugin> to list all supported options"), \
  .callback =    bg_plugin_registry_opt_oa, \
  }

#define BG_PLUGIN_OPT_OV                    \
  { \
  .arg =         "-ov", \
  .help_arg    = "protocol://host/path[?param1=val1[&param2=val2...]]", \
  .help_string = TRS("Set video output plugin. Use -list-ov to list available sinks "\
                     "and -list-plugin-parameters <plugin> to list all supported options"), \
  .callback =    bg_plugin_registry_opt_ov, \
  }

#define BG_PLUGIN_OPT_FA      \
  { \
  .arg =         "-fa", \
  .help_arg    = "plugin[?param1=val1[&param2=val2...]]", \
  .help_string = TRS("Add an audio filter with options to the chain. This option can be "\
                     "given multiple times. Use -list-fa to list available plugins " \
                     "and -list-plugin-parameters <plugin> to list all supported options"), \
  .callback =    bg_plugin_registry_opt_fa, \
  }

#define BG_PLUGIN_OPT_FV      \
  { \
  .arg =         "-fv", \
  .help_arg    = "plugin[?param1=val1[&param2=val2...]]", \
  .help_string = TRS("Add a video filter with options to the chain. This option can be "\
                     "given multibple times. Use -list-fv to list available plugins " \
                     "and -list-plugin-parameters <plugin> to list all supported options"), \
  .callback =    bg_plugin_registry_opt_fv, \
  }

#define BG_PLUGIN_OPT_RA                        \
  { \
  .arg =         "-ra", \
  .help_arg    = "plugin[?param1=val1[&param2=val2...]]", \
  .help_string = TRS("Select audio recoder plugin. Use -list-ra to list available plugins " \
                     "and -list-plugin-parameters <plugin> to list all supported options"), \
  .callback =    bg_plugin_registry_opt_ra, \
  }

#define BG_PLUGIN_OPT_RV      \
  { \
  .arg =         "-rv", \
  .help_arg    = "plugin[?param1=val1[&param2=val2...]]", \
  .help_string = TRS("Use -list-rv to list available plugins " \
                     "and -list-plugin-parameters <plugin> to list all supported options"), \
  .callback =    bg_plugin_registry_opt_rv, \
  }

#define BG_PLUGIN_OPT_VIS     \
  { \
  .arg =         "-vis", \
  .help_arg    = "plugin[?param1=val1[&param2=val2...]]", \
  .help_string = TRS("Select a music visualization plugin" \
                     "Use -list-vis to list available plugins " \
                     "and -list-plugin-parameters <plugin> to list all supported options"), \
  .callback =    bg_plugin_registry_opt_vis, \
  }

char * bg_get_default_sink_uri(int plugin_type);

#define bg_rb_plugin_name "i_rb"
const bg_plugin_common_t * bg_rb_plugin_get(void);
bg_plugin_info_t * bg_rb_plugin_get_info(void);
void * bg_rb_plugin_create(void);

bg_cfg_ctx_t * bg_plugin_config_get_ctx(bg_plugin_type_t type);

const gavl_dictionary_t * bg_plugin_config_get_section(bg_plugin_type_t type);

char * bg_plugin_registry_get_cache_file_name();

/* plstream */

#define bg_plstream_name "i_plstream"
const bg_plugin_common_t* bg_plstream_get(void);
bg_plugin_info_t * bg_plstream_get_info(void);
void * bg_plstream_create(void);


#endif // BG_PLUGINREGISTRY_H_INCLUDED

