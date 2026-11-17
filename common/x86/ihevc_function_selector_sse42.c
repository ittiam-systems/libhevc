/******************************************************************************
*
* Copyright (C) 2026 Ittiam Systems Pvt Ltd, Bangalore
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at:
*
* http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*
******************************************************************************/
/**
*******************************************************************************
* @file
*  ihevc_function_selector_sse42.c
*
* @brief
*  Contains functions to initialize function pointers used in hevc
*
* @author
*  Naveen
*
* @par List of Functions:
* @remarks
*  None
*
*******************************************************************************
*/
/*****************************************************************************/
/* File Includes                                                             */
/*****************************************************************************/
#include "ihevc_function_selector.h"

void ihevc_init_function_ptr_sse42(ihevc_func_selector_t *ps_func_selector)
{
    ps_func_selector->ihevc_deblk_chroma_horz_fptr                      =  &ihevc_deblk_chroma_horz_ssse3;
    ps_func_selector->ihevc_deblk_chroma_vert_fptr                      =  &ihevc_deblk_chroma_vert_ssse3;
    ps_func_selector->ihevc_deblk_422chroma_horz_fptr                   =  &ihevc_deblk_chroma_horz_ssse3;
    ps_func_selector->ihevc_deblk_422chroma_vert_fptr                   =  &ihevc_deblk_chroma_vert_ssse3;
    ps_func_selector->ihevc_deblk_luma_vert_fptr                        =  &ihevc_deblk_luma_vert_ssse3;
    ps_func_selector->ihevc_deblk_luma_horz_fptr                        =  &ihevc_deblk_luma_horz_ssse3;
    ps_func_selector->ihevc_inter_pred_chroma_copy_fptr                 =  &ihevc_inter_pred_chroma_copy_sse42;
    ps_func_selector->ihevc_inter_pred_chroma_copy_w16out_fptr          =  &ihevc_inter_pred_chroma_copy_w16out_sse42;
    ps_func_selector->ihevc_inter_pred_chroma_horz_fptr                 =  &ihevc_inter_pred_chroma_horz_ssse3;
    ps_func_selector->ihevc_inter_pred_chroma_horz_w16out_fptr          =  &ihevc_inter_pred_chroma_horz_w16out_ssse3;
    ps_func_selector->ihevc_inter_pred_chroma_vert_fptr                 =  &ihevc_inter_pred_chroma_vert_ssse3;
    ps_func_selector->ihevc_inter_pred_chroma_vert_w16inp_fptr          =  &ihevc_inter_pred_chroma_vert_w16inp_ssse3;
    ps_func_selector->ihevc_inter_pred_chroma_vert_w16inp_w16out_fptr   =  &ihevc_inter_pred_chroma_vert_w16inp_w16out_ssse3;
    ps_func_selector->ihevc_inter_pred_chroma_vert_w16out_fptr          =  &ihevc_inter_pred_chroma_vert_w16out_ssse3;
    ps_func_selector->ihevc_inter_pred_luma_horz_fptr                   =  &ihevc_inter_pred_luma_horz_ssse3;
    ps_func_selector->ihevc_inter_pred_luma_vert_fptr                   =  &ihevc_inter_pred_luma_vert_ssse3;
    ps_func_selector->ihevc_inter_pred_luma_vert_w16out_fptr            =  &ihevc_inter_pred_luma_vert_w16out_ssse3;
    ps_func_selector->ihevc_inter_pred_luma_vert_w16inp_fptr            =  &ihevc_inter_pred_luma_vert_w16inp_ssse3;
    ps_func_selector->ihevc_inter_pred_luma_copy_fptr                   =  &ihevc_inter_pred_luma_copy_ssse3;
    ps_func_selector->ihevc_inter_pred_luma_copy_w16out_fptr            =  &ihevc_inter_pred_luma_copy_w16out_sse42;
    ps_func_selector->ihevc_inter_pred_luma_horz_w16out_fptr            =  &ihevc_inter_pred_luma_horz_w16out_ssse3;
    ps_func_selector->ihevc_inter_pred_luma_vert_w16inp_w16out_fptr     =  &ihevc_inter_pred_luma_vert_w16inp_w16out_ssse3;
    ps_func_selector->ihevc_intra_pred_chroma_ref_substitution_fptr     =  &ihevc_intra_pred_chroma_ref_substitution;
    ps_func_selector->ihevc_intra_pred_luma_ref_substitution_fptr       =  &ihevc_intra_pred_luma_ref_substitution;
    ps_func_selector->ihevc_intra_pred_luma_ref_subst_all_avlble_fptr   =  &ihevc_intra_pred_luma_ref_subst_all_avlble;
    ps_func_selector->ihevc_intra_pred_ref_filtering_fptr               =  &ihevc_intra_pred_ref_filtering_sse42;
    ps_func_selector->ihevc_intra_pred_chroma_ref_filtering_fptr        =  &ihevc_intra_pred_chroma_ref_filtering;
    ps_func_selector->ihevc_intra_pred_chroma_dc_fptr                   =  &ihevc_intra_pred_chroma_dc_sse42;
    ps_func_selector->ihevc_intra_pred_chroma_horz_fptr                 =  &ihevc_intra_pred_chroma_horz_ssse3;
    ps_func_selector->ihevc_intra_pred_chroma_mode2_fptr                =  &ihevc_intra_pred_chroma_mode2_ssse3;
    ps_func_selector->ihevc_intra_pred_chroma_mode_18_34_fptr           =  &ihevc_intra_pred_chroma_mode_18_34_ssse3;
    ps_func_selector->ihevc_intra_pred_chroma_mode_27_to_33_fptr        =  &ihevc_intra_pred_chroma_mode_27_to_33_ssse3;
    ps_func_selector->ihevc_intra_pred_chroma_mode_3_to_9_fptr          =  &ihevc_intra_pred_chroma_mode_3_to_9_ssse3;
    ps_func_selector->ihevc_intra_pred_chroma_planar_fptr               =  &ihevc_intra_pred_chroma_planar_sse42;
    ps_func_selector->ihevc_intra_pred_chroma_ver_fptr                  =  &ihevc_intra_pred_chroma_ver_ssse3;
    ps_func_selector->ihevc_intra_pred_chroma_mode_11_to_17_fptr        =  &ihevc_intra_pred_chroma_mode_11_to_17_ssse3;
    ps_func_selector->ihevc_intra_pred_chroma_mode_19_to_25_fptr        =  &ihevc_intra_pred_chroma_mode_19_to_25_ssse3;
    ps_func_selector->ihevc_intra_pred_luma_mode_11_to_17_fptr          =  &ihevc_intra_pred_luma_mode_11_to_17_sse42;
    ps_func_selector->ihevc_intra_pred_luma_mode_19_to_25_fptr          =  &ihevc_intra_pred_luma_mode_19_to_25_sse42;
    ps_func_selector->ihevc_intra_pred_luma_dc_fptr                     =  &ihevc_intra_pred_luma_dc_sse42;
    ps_func_selector->ihevc_intra_pred_luma_horz_fptr                   =  &ihevc_intra_pred_luma_horz_sse42;
    ps_func_selector->ihevc_intra_pred_luma_mode2_fptr                  =  &ihevc_intra_pred_luma_mode2_ssse3;
    ps_func_selector->ihevc_intra_pred_luma_mode_18_34_fptr             =  &ihevc_intra_pred_luma_mode_18_34_ssse3;
    ps_func_selector->ihevc_intra_pred_luma_mode_27_to_33_fptr          =  &ihevc_intra_pred_luma_mode_27_to_33_sse42;
    ps_func_selector->ihevc_intra_pred_luma_mode_3_to_9_fptr            =  &ihevc_intra_pred_luma_mode_3_to_9_sse42;
    ps_func_selector->ihevc_intra_pred_luma_planar_fptr                 =  &ihevc_intra_pred_luma_planar_ssse3;
    ps_func_selector->ihevc_intra_pred_luma_ver_fptr                    =  &ihevc_intra_pred_luma_ver_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_ref_substitution_fptr =  &ihevc_hbd_intra_pred_chroma_ref_substitution;
    ps_func_selector->ihevc_hbd_intra_pred_luma_ref_substitution_fptr   =  &ihevc_hbd_intra_pred_luma_ref_substitution_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_ref_filtering_fptr           =  &ihevc_hbd_intra_pred_ref_filtering_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_ref_filtering_fptr    =  &ihevc_hbd_intra_pred_chroma_ref_filtering;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_dc_fptr               =  &ihevc_hbd_intra_pred_chroma_dc_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_horz_fptr             =  &ihevc_hbd_intra_pred_chroma_horz_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode2_fptr            =  &ihevc_hbd_intra_pred_chroma_mode2_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode_18_34_fptr       =  &ihevc_hbd_intra_pred_chroma_mode_18_34_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode_27_to_33_fptr    =  &ihevc_hbd_intra_pred_chroma_mode_27_to_33_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode_3_to_9_fptr      =  &ihevc_hbd_intra_pred_chroma_mode_3_to_9_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_planar_fptr           =  &ihevc_hbd_intra_pred_chroma_planar_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_ver_fptr              =  &ihevc_hbd_intra_pred_chroma_ver_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode_11_to_17_fptr    =  &ihevc_hbd_intra_pred_chroma_mode_11_to_17_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode_19_to_25_fptr    =  &ihevc_hbd_intra_pred_chroma_mode_19_to_25_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode_11_to_17_fptr      =  &ihevc_hbd_intra_pred_luma_mode_11_to_17_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode_19_to_25_fptr      =  &ihevc_hbd_intra_pred_luma_mode_19_to_25_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_luma_dc_fptr                 =  &ihevc_hbd_intra_pred_luma_dc_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_luma_horz_fptr               =  &ihevc_hbd_intra_pred_luma_horz_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode2_fptr              =  &ihevc_hbd_intra_pred_luma_mode2_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode_18_34_fptr         =  &ihevc_hbd_intra_pred_luma_mode_18_34_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode_27_to_33_fptr      =  &ihevc_hbd_intra_pred_luma_mode_27_to_33_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode_3_to_9_fptr        =  &ihevc_hbd_intra_pred_luma_mode_3_to_9_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_luma_planar_fptr             =  &ihevc_hbd_intra_pred_luma_planar_sse42;
    ps_func_selector->ihevc_hbd_intra_pred_luma_ver_fptr                =  &ihevc_hbd_intra_pred_luma_ver_sse42;
    ps_func_selector->ihevc_itrans_4x4_ttype1_fptr                      =  &ihevc_itrans_4x4_ttype1;
    ps_func_selector->ihevc_itrans_4x4_fptr                             =  &ihevc_itrans_4x4;
    ps_func_selector->ihevc_itrans_8x8_fptr                             =  &ihevc_itrans_8x8;
    ps_func_selector->ihevc_itrans_16x16_fptr                           =  &ihevc_itrans_16x16;
    ps_func_selector->ihevc_itrans_32x32_fptr                           =  &ihevc_itrans_32x32;
    ps_func_selector->ihevc_itrans_res_4x4_ttype1_fptr                  =  &ihevc_itrans_res_4x4_ttype1;
    ps_func_selector->ihevc_itrans_res_4x4_fptr                         =  &ihevc_itrans_res_4x4;
    ps_func_selector->ihevc_itrans_res_8x8_fptr                         =  &ihevc_itrans_res_8x8;
    ps_func_selector->ihevc_itrans_res_16x16_fptr                       =  &ihevc_itrans_res_16x16;
    ps_func_selector->ihevc_itrans_res_32x32_fptr                       =  &ihevc_itrans_res_32x32;
    ps_func_selector->ihevc_itrans_res_dc_fptr                          =  &ihevc_itrans_res_dc;
    ps_func_selector->ihevc_itrans_recon_4x4_ttype1_fptr                =  &ihevc_itrans_recon_4x4_ttype1_sse42;
    ps_func_selector->ihevc_itrans_recon_4x4_fptr                       =  &ihevc_itrans_recon_4x4_sse42;
    ps_func_selector->ihevc_itrans_recon_8x8_fptr                       =  &ihevc_itrans_recon_8x8_sse42;
    ps_func_selector->ihevc_itrans_recon_16x16_fptr                     =  &ihevc_itrans_recon_16x16_ssse3;
    ps_func_selector->ihevc_itrans_recon_32x32_fptr                     =  &ihevc_itrans_recon_32x32_sse42;
    ps_func_selector->ihevc_chroma_itrans_recon_4x4_fptr                =  &ihevc_chroma_itrans_recon_4x4;
    ps_func_selector->ihevc_chroma_itrans_recon_8x8_fptr                =  &ihevc_chroma_itrans_recon_8x8;
    ps_func_selector->ihevc_chroma_itrans_recon_16x16_fptr              =  &ihevc_chroma_itrans_recon_16x16;
    ps_func_selector->ihevc_chroma_itrans_recon_32x32_fptr              =  &ihevc_chroma_itrans_recon_32x32;
    ps_func_selector->ihevc_recon_4x4_ttype1_fptr                       =  &ihevc_recon_4x4_ttype1;
    ps_func_selector->ihevc_recon_4x4_fptr                              =  &ihevc_recon_4x4;
    ps_func_selector->ihevc_recon_8x8_fptr                              =  &ihevc_recon_8x8;
    ps_func_selector->ihevc_recon_16x16_fptr                            =  &ihevc_recon_16x16;
    ps_func_selector->ihevc_recon_32x32_fptr                            =  &ihevc_recon_32x32;
    ps_func_selector->ihevc_chroma_recon_4x4_fptr                       =  &ihevc_chroma_recon_4x4;
    ps_func_selector->ihevc_chroma_recon_8x8_fptr                       =  &ihevc_chroma_recon_8x8;
    ps_func_selector->ihevc_chroma_recon_16x16_fptr                     =  &ihevc_chroma_recon_16x16;
    ps_func_selector->ihevc_chroma_recon_32x32_fptr                     =  &ihevc_chroma_recon_32x32;
    ps_func_selector->ihevc_memset_16bit_mul_8_fptr                     =  &ihevc_memset_16bit_mul_8;
    ps_func_selector->ihevc_memset_16bit_fptr                           =  &ihevc_memset_16bit;
    ps_func_selector->ihevc_pad_left_luma_fptr                          =  &ihevc_pad_left_luma_ssse3;
    ps_func_selector->ihevc_pad_left_chroma_fptr                        =  &ihevc_pad_left_chroma_ssse3;
    ps_func_selector->ihevc_pad_right_luma_fptr                         =  &ihevc_pad_right_luma_ssse3;
    ps_func_selector->ihevc_pad_right_chroma_fptr                       =  &ihevc_pad_right_chroma_ssse3;
    ps_func_selector->ihevc_pad_top_fptr                                =  &ihevc_pad_top;
    ps_func_selector->ihevc_pad_bottom_fptr                             =  &ihevc_pad_bottom;
    ps_func_selector->ihevc_pad_horz_luma_fptr                          =  &ihevc_pad_horz_luma;
    ps_func_selector->ihevc_pad_horz_chroma_fptr                        =  &ihevc_pad_horz_chroma;
    ps_func_selector->ihevc_pad_vert_fptr                               =  &ihevc_pad_vert;
    ps_func_selector->ihevc_hbd_pad_left_luma_fptr                      =  &ihevc_hbd_pad_left_luma;
    ps_func_selector->ihevc_hbd_pad_left_chroma_fptr                    =  &ihevc_hbd_pad_left_chroma;
    ps_func_selector->ihevc_hbd_pad_right_luma_fptr                     =  &ihevc_hbd_pad_right_luma;
    ps_func_selector->ihevc_hbd_pad_right_chroma_fptr                   =  &ihevc_hbd_pad_right_chroma;
    ps_func_selector->ihevc_hbd_pad_top_fptr                            =  &ihevc_hbd_pad_top;
    ps_func_selector->ihevc_hbd_pad_bottom_fptr                         =  &ihevc_hbd_pad_bottom;
    ps_func_selector->ihevc_hbd_pad_horz_luma_fptr                      =  &ihevc_hbd_pad_horz_luma;
    ps_func_selector->ihevc_hbd_pad_horz_chroma_fptr                    =  &ihevc_hbd_pad_horz_chroma;
    ps_func_selector->ihevc_hbd_pad_vert_fptr                           =  &ihevc_hbd_pad_vert;
    ps_func_selector->ihevc_weighted_pred_bi_fptr                       =  &ihevc_weighted_pred_bi_sse42;
    ps_func_selector->ihevc_weighted_pred_bi_default_fptr               =  &ihevc_weighted_pred_bi_default_sse42;
    ps_func_selector->ihevc_weighted_pred_uni_fptr                      =  &ihevc_weighted_pred_uni_sse42;
    ps_func_selector->ihevc_weighted_pred_chroma_bi_fptr                =  &ihevc_weighted_pred_chroma_bi_sse42;
    ps_func_selector->ihevc_weighted_pred_chroma_bi_default_fptr        =  &ihevc_weighted_pred_chroma_bi_default_ssse3;
    ps_func_selector->ihevc_weighted_pred_chroma_uni_fptr               =  &ihevc_weighted_pred_chroma_uni_sse42;
    ps_func_selector->ihevc_sao_band_offset_luma_fptr                   =  &ihevc_sao_band_offset_luma_ssse3;
    ps_func_selector->ihevc_sao_band_offset_chroma_fptr                 =  &ihevc_sao_band_offset_chroma_ssse3;
    ps_func_selector->ihevc_sao_edge_offset_class0_fptr                 =  &ihevc_sao_edge_offset_class0_ssse3;
    ps_func_selector->ihevc_sao_edge_offset_class0_chroma_fptr          =  &ihevc_sao_edge_offset_class0_chroma_ssse3;
    ps_func_selector->ihevc_sao_edge_offset_class1_fptr                 =  &ihevc_sao_edge_offset_class1_ssse3;
    ps_func_selector->ihevc_sao_edge_offset_class1_chroma_fptr          =  &ihevc_sao_edge_offset_class1_chroma_ssse3;
    ps_func_selector->ihevc_sao_edge_offset_class2_fptr                 =  &ihevc_sao_edge_offset_class2_ssse3;
    ps_func_selector->ihevc_sao_edge_offset_class2_chroma_fptr          =  &ihevc_sao_edge_offset_class2_chroma_ssse3;
    ps_func_selector->ihevc_sao_edge_offset_class3_fptr                 =  &ihevc_sao_edge_offset_class3_ssse3;
    ps_func_selector->ihevc_sao_edge_offset_class3_chroma_fptr          =  &ihevc_sao_edge_offset_class3_chroma_ssse3;
    ps_func_selector->ihevc_hbd_sao_band_offset_luma_fptr               =  &ihevc_hbd_sao_band_offset_luma_sse42;
    ps_func_selector->ihevc_hbd_sao_band_offset_chroma_fptr             =  &ihevc_hbd_sao_band_offset_chroma_sse42;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class0_fptr             =  &ihevc_hbd_sao_edge_offset_class0_sse42;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class0_chroma_fptr      =  &ihevc_hbd_sao_edge_offset_class0_chroma_sse42;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class1_fptr             =  &ihevc_hbd_sao_edge_offset_class1_sse42;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class1_chroma_fptr      =  &ihevc_hbd_sao_edge_offset_class1_chroma_sse42;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class2_fptr             =  &ihevc_hbd_sao_edge_offset_class2_sse42;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class2_chroma_fptr      =  &ihevc_hbd_sao_edge_offset_class2_chroma_sse42;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class3_fptr             =  &ihevc_hbd_sao_edge_offset_class3_sse42;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class3_chroma_fptr      =  &ihevc_hbd_sao_edge_offset_class3_chroma_sse42;
    ps_func_selector->ihevc_hbd_deblk_luma_vert_fptr                    =  &ihevc_hbd_deblk_luma_vert_sse42;
    ps_func_selector->ihevc_hbd_deblk_luma_horz_fptr                    =  &ihevc_hbd_deblk_luma_horz_sse42;
    ps_func_selector->ihevc_hbd_deblk_chroma_vert_fptr                  =  &ihevc_hbd_deblk_chroma_vert_sse42;
    ps_func_selector->ihevc_hbd_deblk_chroma_horz_fptr                  =  &ihevc_hbd_deblk_chroma_horz_sse42;
    ps_func_selector->ihevc_hbd_deblk_422chroma_vert_fptr               =  &ihevc_hbd_deblk_chroma_vert_sse42;
    ps_func_selector->ihevc_hbd_deblk_422chroma_horz_fptr               =  &ihevc_hbd_deblk_chroma_horz_sse42;
    ps_func_selector->ihevc_hbd_itrans_recon_4x4_ttype1_fptr            =  &ihevc_hbd_itrans_recon_4x4_ttype1_sse42;
    ps_func_selector->ihevc_hbd_itrans_recon_4x4_fptr                   =  &ihevc_hbd_itrans_recon_4x4_sse42;
    ps_func_selector->ihevc_hbd_itrans_recon_8x8_fptr                   =  &ihevc_hbd_itrans_recon_8x8_sse42;
    ps_func_selector->ihevc_hbd_itrans_recon_16x16_fptr                 =  &ihevc_hbd_itrans_recon_16x16_sse42;
    ps_func_selector->ihevc_hbd_itrans_recon_32x32_fptr                 =  &ihevc_hbd_itrans_recon_32x32_sse42;
    ps_func_selector->ihevc_hbd_chroma_itrans_recon_4x4_fptr            =  &ihevc_hbd_chroma_itrans_recon_4x4_sse42;
    ps_func_selector->ihevc_hbd_chroma_itrans_recon_8x8_fptr            =  &ihevc_hbd_chroma_itrans_recon_8x8_sse42;
    ps_func_selector->ihevc_hbd_chroma_itrans_recon_16x16_fptr          =  &ihevc_hbd_chroma_itrans_recon_16x16_sse42;
    ps_func_selector->ihevc_hbd_chroma_itrans_recon_32x32_fptr          =  &ihevc_hbd_chroma_itrans_recon_32x32;
    ps_func_selector->ihevc_hbd_recon_4x4_ttype1_fptr                   =  &ihevc_hbd_recon_4x4_ttype1;
    ps_func_selector->ihevc_hbd_recon_4x4_fptr                          =  &ihevc_hbd_recon_4x4;
    ps_func_selector->ihevc_hbd_recon_8x8_fptr                          =  &ihevc_hbd_recon_8x8;
    ps_func_selector->ihevc_hbd_recon_16x16_fptr                        =  &ihevc_hbd_recon_16x16;
    ps_func_selector->ihevc_hbd_recon_32x32_fptr                        =  &ihevc_hbd_recon_32x32;
    ps_func_selector->ihevc_hbd_chroma_recon_4x4_fptr                   =  &ihevc_hbd_chroma_recon_4x4;
    ps_func_selector->ihevc_hbd_chroma_recon_8x8_fptr                   =  &ihevc_hbd_chroma_recon_8x8;
    ps_func_selector->ihevc_hbd_chroma_recon_16x16_fptr                 =  &ihevc_hbd_chroma_recon_16x16;
    ps_func_selector->ihevc_hbd_chroma_recon_32x32_fptr                 =  &ihevc_hbd_chroma_recon_32x32;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_copy_fptr             =  &ihevc_hbd_inter_pred_chroma_copy_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_copy_w16out_fptr      =  &ihevc_hbd_inter_pred_chroma_copy_w16out_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_horz_fptr             =  &ihevc_hbd_inter_pred_chroma_horz_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_horz_w16out_fptr      =  &ihevc_hbd_inter_pred_chroma_horz_w16out_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_vert_fptr             =  &ihevc_hbd_inter_pred_chroma_vert_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_vert_w16inp_fptr      =  &ihevc_hbd_inter_pred_chroma_vert_w16inp_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_vert_w16inp_w16out_fptr =  &ihevc_hbd_inter_pred_chroma_vert_w16inp_w16out_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_vert_w16out_fptr      =  &ihevc_hbd_inter_pred_chroma_vert_w16out_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_luma_horz_fptr               =  &ihevc_hbd_inter_pred_luma_horz_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_luma_vert_fptr               =  &ihevc_hbd_inter_pred_luma_vert_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_luma_vert_w16out_fptr        =  &ihevc_hbd_inter_pred_luma_vert_w16out_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_luma_vert_w16inp_fptr        =  &ihevc_hbd_inter_pred_luma_vert_w16inp_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_luma_copy_fptr               =  &ihevc_hbd_inter_pred_luma_copy_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_luma_copy_w16out_fptr        =  &ihevc_hbd_inter_pred_luma_copy_w16out_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_luma_horz_w16out_fptr        =  &ihevc_hbd_inter_pred_luma_horz_w16out_sse42;
    ps_func_selector->ihevc_hbd_inter_pred_luma_vert_w16inp_w16out_fptr =  &ihevc_hbd_inter_pred_luma_vert_w16inp_w16out_sse42;
    ps_func_selector->ihevc_hbd_weighted_pred_uni_fptr                  =  &ihevc_hbd_weighted_pred_uni_sse42;
    ps_func_selector->ihevc_hbd_weighted_pred_bi_fptr                   =  &ihevc_hbd_weighted_pred_bi_sse42;
    ps_func_selector->ihevc_hbd_weighted_pred_bi_default_fptr           =  &ihevc_hbd_weighted_pred_bi_default_sse42;
    ps_func_selector->ihevc_hbd_weighted_pred_chroma_uni_fptr           =  &ihevc_hbd_weighted_pred_chroma_uni_sse42;
    ps_func_selector->ihevc_hbd_weighted_pred_chroma_bi_fptr            =  &ihevc_hbd_weighted_pred_chroma_bi_sse42;
    ps_func_selector->ihevc_hbd_weighted_pred_chroma_bi_default_fptr    =  &ihevc_hbd_weighted_pred_chroma_bi_default_sse42;
}
