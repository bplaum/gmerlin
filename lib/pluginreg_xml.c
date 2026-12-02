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



#include <string.h>
#include <locale.h>

#include <gmerlin/pluginregistry.h>
#include <pluginreg_priv.h>
#include <gmerlin/utils.h>
#include <gmerlin/xmlutils.h>
#include <gmerlin/bggavl.h>


static const struct
  {
  char * name;
  bg_plugin_type_t type;
  }
type_names[] =
  {
    { "Input",                   BG_PLUGIN_INPUT },
    { "OutputAudio",             BG_PLUGIN_OUTPUT_AUDIO },
    { "OutputVideo",             BG_PLUGIN_OUTPUT_VIDEO     },
    { "Encoder",                 BG_PLUGIN_ENCODER          },
    { "ImageReader",             BG_PLUGIN_IMAGE_READER     },
    { "ImageWriter",             BG_PLUGIN_IMAGE_WRITER     },
    { "AudioFilter",             BG_PLUGIN_FILTER_AUDIO     },
    { "VideoFilter",             BG_PLUGIN_FILTER_VIDEO     },
    { "Visualization",           BG_PLUGIN_VISUALIZATION    },
    { "AudioCompressor",         BG_PLUGIN_COMPRESSOR_AUDIO },
    { "VideoCompressor",         BG_PLUGIN_COMPRESSOR_VIDEO },
    { "AudioDecompressor",       BG_PLUGIN_DECOMPRESSOR_AUDIO },
    { "VideoDecompressor",       BG_PLUGIN_DECOMPRESSOR_VIDEO },
    { "ResourceDetector",        BG_PLUGIN_RESOURCE_DETECTOR },
    { "BackendMDB",              BG_PLUGIN_BACKEND_MDB     },
    { "BackendRenderer",         BG_PLUGIN_BACKEND_RENDERER   },
    { "FrontendMDB",             BG_PLUGIN_FRONTEND_MDB     },
    { "FrontendRenderer",        BG_PLUGIN_FRONTEND_RENDERER   },
    { "Control",                 BG_PLUGIN_CONTROL   },
    { NULL,                      BG_PLUGIN_NONE }
  };


static const char * const plugin_key            = "PLUGIN";
static const char * const plugin_registry_key   = "PLUGIN_REGISTRY2";

static const char * const dict_key              = "DICT";




const char * bg_plugin_type_to_string(bg_plugin_type_t type)
  {
  int idx = 0;
  while(type_names[idx].name)
    {
    if(type == type_names[idx].type)
      {
      return type_names[idx].name;
      }
    idx++;
    }
  return NULL;
  }

bg_plugin_type_t bg_plugin_type_from_string(const char * name)
  {
  int idx = 0;
  while(type_names[idx].name)
    {
    if(!strcmp(name, type_names[idx].name))
      {
      return type_names[idx].type;
      }
    idx++;
    }
  return 0;
  }


static bg_plugin_info_t * load_plugin(xmlDocPtr doc, xmlNodePtr node)
  {
  xmlNodePtr cur;
  bg_plugin_info_t * ret;
  
  ret = calloc(1, sizeof(*ret));
  
  cur = node->children;
    
  while(cur)
    {
    if(!cur->name)
      {
      cur = cur->next;
      continue;
      }

    if(!BG_XML_STRCMP(cur->name, dict_key))
      {
      bg_xml_2_dictionary(cur, &ret->dict);
      cur = cur->next;
      continue;
      }
    cur = cur->next;
    }
  return ret;
  }


static void save_plugin(xmlNodePtr parent, const bg_plugin_info_t * info)
  {
  xmlNodePtr xml_plugin;
  xmlNodePtr xml_item;
  // fprintf(stderr, "Save plugin: %s\n", bg_plugin_info_get_name(info));
  
  xmlAddChild(parent, BG_XML_NEW_TEXT("\n"));
    
  xml_plugin = xmlNewTextChild(parent, NULL,
                               (xmlChar*)plugin_key, NULL);
  xmlAddChild(xml_plugin, BG_XML_NEW_TEXT("\n"));
  
  xml_item = xmlNewTextChild(xml_plugin, NULL, (xmlChar*)dict_key, NULL);

  bg_dictionary_2_xml(xml_item, &info->dict, 2);
  
  
  }

bg_plugin_info_t * bg_plugin_registry_load(const char * filename)
  {
  bg_plugin_info_t * ret;
  bg_plugin_info_t * end;
  bg_plugin_info_t * new;

  xmlDocPtr xml_doc;
  xmlNodePtr node;
  ret = NULL;
  end = NULL;
  
  xml_doc = bg_xml_parse_file(filename, 1);

  if(!xml_doc)
    return NULL;

  node = xml_doc->children;

  if(BG_XML_STRCMP(node->name, plugin_registry_key))
    {
    xmlFreeDoc(xml_doc);
    return NULL;
    }

  node = node->children;
    
  while(node)
    {
    if(node->name && !BG_XML_STRCMP(node->name, plugin_key))
      {
      new = load_plugin(xml_doc, node);
      if(!ret)
        {
        ret = new;
        end = ret;
        }
      else
        {
        end->next = new;
        end = end->next;
        }
      }
    node = node->next;
    }
  
  xmlFreeDoc(xml_doc);
  
  return ret;
  }


void bg_plugin_registry_save(bg_plugin_info_t * info)
  {
  xmlDocPtr  xml_doc;
  xmlNodePtr xml_registry;
  char * filename;

  filename = bg_plugin_registry_get_cache_file_name();

  if(!filename)
    return;
  
  xml_doc = xmlNewDoc((xmlChar*)"1.0");
  xml_registry = xmlNewDocRawNode(xml_doc, NULL, (xmlChar*)plugin_registry_key, NULL);
  xmlDocSetRootElement(xml_doc, xml_registry);
  while(info)
    {
    if(bg_plugin_info_get_module_filename(info)) /* We save only external plugins */
      save_plugin(xml_registry, info);
    info = info->next;
    }
  
  xmlAddChild(xml_registry, BG_XML_NEW_TEXT("\n"));

  bg_xml_save_file(xml_doc, filename, 1);
  xmlFreeDoc(xml_doc);
  free(filename);
  }
