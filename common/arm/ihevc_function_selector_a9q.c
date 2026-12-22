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
*  ihevc_function_selector_a9q.c
*
* @brief
*  Contains functions to initialize a9q function pointers used in hevc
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

void ihevc_init_function_ptr_a9q(ihevc_func_selector_t *ps_func_selector)
{
    ps_func_selector->ihevc_deblk_chroma_horz_fptr                      =  &ihevc_deblk_chroma_horz_a9q;
    ps_func_selector->ihevc_deblk_chroma_vert_fptr                      =  &ihevc_deblk_chroma_vert_a9q;
    ps_func_selector->ihevc_deblk_luma_vert_fptr                        =  &ihevc_deblk_luma_vert_a9q;
    ps_func_selector->ihevc_deblk_luma_horz_fptr                        =  &ihevc_deblk_luma_horz_a9q;
    ps_func_selector->ihevc_deblk_422chroma_vert_fptr                   =  &ihevc_deblk_chroma_vert_a9q;
    ps_func_selector->ihevc_deblk_422chroma_horz_fptr                   =  &ihevc_deblk_chroma_horz_a9q;
    ps_func_selector->ihevc_inter_pred_chroma_copy_fptr                 =  &ihevc_inter_pred_chroma_copy_a9q;
    ps_func_selector->ihevc_inter_pred_chroma_copy_w16out_fptr          =  &ihevc_inter_pred_chroma_copy_w16out_a9q;
    ps_func_selector->ihevc_inter_pred_chroma_horz_fptr                 =  &ihevc_inter_pred_chroma_horz_a9q;
    ps_func_selector->ihevc_inter_pred_chroma_horz_w16out_fptr          =  &ihevc_inter_pred_chroma_horz_w16out_a9q;
    ps_func_selector->ihevc_inter_pred_chroma_vert_fptr                 =  &ihevc_inter_pred_chroma_vert_a9q;
    ps_func_selector->ihevc_inter_pred_chroma_vert_w16inp_fptr          =  &ihevc_inter_pred_chroma_vert_w16inp_a9q;
    ps_func_selector->ihevc_inter_pred_chroma_vert_w16inp_w16out_fptr   =  &ihevc_inter_pred_chroma_vert_w16inp_w16out_a9q;
    ps_func_selector->ihevc_inter_pred_chroma_vert_w16out_fptr          =  &ihevc_inter_pred_chroma_vert_w16out_a9q;
    ps_func_selector->ihevc_inter_pred_luma_horz_fptr                   =  &ihevc_inter_pred_luma_horz_a9q;
    ps_func_selector->ihevc_inter_pred_luma_vert_fptr                   =  &ihevc_inter_pred_luma_vert_a9q;
    ps_func_selector->ihevc_inter_pred_luma_vert_w16out_fptr            =  &ihevc_inter_pred_luma_vert_w16out_a9q;
    ps_func_selector->ihevc_inter_pred_luma_vert_w16inp_fptr            =  &ihevc_inter_pred_luma_vert_w16inp_a9q;
    ps_func_selector->ihevc_inter_pred_luma_copy_fptr                   =  &ihevc_inter_pred_luma_copy_a9q;
    ps_func_selector->ihevc_inter_pred_luma_copy_w16out_fptr            =  &ihevc_inter_pred_luma_copy_w16out_a9q;
    ps_func_selector->ihevc_inter_pred_luma_horz_w16out_fptr            =  &ihevc_inter_pred_luma_horz_w16out_a9q;
    ps_func_selector->ihevc_inter_pred_luma_vert_w16inp_w16out_fptr     =  &ihevc_inter_pred_luma_vert_w16inp_w16out_a9q;
    ps_func_selector->ihevc_intra_pred_chroma_ref_substitution_fptr     =  &ihevc_intra_pred_chroma_ref_substitution_a9q;
    ps_func_selector->ihevc_intra_pred_luma_ref_substitution_fptr       =  &ihevc_intra_pred_luma_ref_substitution_a9q;
    ps_func_selector->ihevc_intra_pred_luma_ref_subst_all_avlble_fptr   =  &ihevc_intra_pred_luma_ref_subst_all_avlble;
    ps_func_selector->ihevc_intra_pred_ref_filtering_fptr               =  &ihevc_intra_pred_ref_filtering_neonintr;
    ps_func_selector->ihevc_intra_pred_chroma_ref_filtering_fptr        =  &ihevc_intra_pred_chroma_ref_filtering;
    ps_func_selector->ihevc_intra_pred_chroma_dc_fptr                   =  &ihevc_intra_pred_chroma_dc_a9q;
    ps_func_selector->ihevc_intra_pred_chroma_horz_fptr                 =  &ihevc_intra_pred_chroma_horz_a9q;
    ps_func_selector->ihevc_intra_pred_chroma_mode2_fptr                =  &ihevc_intra_pred_chroma_mode2_a9q;
    ps_func_selector->ihevc_intra_pred_chroma_mode_18_34_fptr           =  &ihevc_intra_pred_chroma_mode_18_34_a9q;
    ps_func_selector->ihevc_intra_pred_chroma_mode_27_to_33_fptr        =  &ihevc_intra_pred_chroma_mode_27_to_33_a9q;
    ps_func_selector->ihevc_intra_pred_chroma_mode_3_to_9_fptr          =  &ihevc_intra_pred_chroma_mode_3_to_9_a9q;
    ps_func_selector->ihevc_intra_pred_chroma_planar_fptr               =  &ihevc_intra_pred_chroma_planar_a9q;
    ps_func_selector->ihevc_intra_pred_chroma_ver_fptr                  =  &ihevc_intra_pred_chroma_ver_a9q;
    ps_func_selector->ihevc_intra_pred_chroma_mode_11_to_17_fptr        =  &ihevc_intra_pred_chroma_mode_11_to_17_a9q;
    ps_func_selector->ihevc_intra_pred_chroma_mode_19_to_25_fptr        =  &ihevc_intra_pred_chroma_mode_19_to_25_a9q;
    ps_func_selector->ihevc_intra_pred_luma_mode_11_to_17_fptr          =  &ihevc_intra_pred_luma_mode_11_to_17_a9q;
    ps_func_selector->ihevc_intra_pred_luma_mode_19_to_25_fptr          =  &ihevc_intra_pred_luma_mode_19_to_25_a9q;
    ps_func_selector->ihevc_intra_pred_luma_dc_fptr                     =  &ihevc_intra_pred_luma_dc_a9q;
    ps_func_selector->ihevc_intra_pred_luma_horz_fptr                   =  &ihevc_intra_pred_luma_horz_a9q;
    ps_func_selector->ihevc_intra_pred_luma_mode2_fptr                  =  &ihevc_intra_pred_luma_mode2_a9q;
    ps_func_selector->ihevc_intra_pred_luma_mode_18_34_fptr             =  &ihevc_intra_pred_luma_mode_18_34_a9q;
    ps_func_selector->ihevc_intra_pred_luma_mode_27_to_33_fptr          =  &ihevc_intra_pred_luma_mode_27_to_33_a9q;
    ps_func_selector->ihevc_intra_pred_luma_mode_3_to_9_fptr            =  &ihevc_intra_pred_luma_mode_3_to_9_a9q;
    ps_func_selector->ihevc_intra_pred_luma_planar_fptr                 =  &ihevc_intra_pred_luma_planar_a9q;
    ps_func_selector->ihevc_intra_pred_luma_ver_fptr                    =  &ihevc_intra_pred_luma_ver_a9q;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_ref_substitution_fptr =  &ihevc_hbd_intra_pred_chroma_ref_substitution_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_luma_ref_substitution_fptr   =  &ihevc_hbd_intra_pred_luma_ref_substitution_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_ref_filtering_fptr           =  &ihevc_hbd_intra_pred_ref_filtering_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_ref_filtering_fptr    =  &ihevc_hbd_intra_pred_chroma_ref_filtering_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_dc_fptr               =  &ihevc_hbd_intra_pred_chroma_dc_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_horz_fptr             =  &ihevc_hbd_intra_pred_chroma_horz_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode2_fptr            =  &ihevc_hbd_intra_pred_chroma_mode2_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode_18_34_fptr       =  &ihevc_hbd_intra_pred_chroma_mode_18_34_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode_27_to_33_fptr    =  &ihevc_hbd_intra_pred_chroma_mode_27_to_33_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode_3_to_9_fptr      =  &ihevc_hbd_intra_pred_chroma_mode_3_to_9_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_planar_fptr           =  &ihevc_hbd_intra_pred_chroma_planar_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_ver_fptr              =  &ihevc_hbd_intra_pred_chroma_ver_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode_11_to_17_fptr    =  &ihevc_hbd_intra_pred_chroma_mode_11_to_17_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_chroma_mode_19_to_25_fptr    =  &ihevc_hbd_intra_pred_chroma_mode_19_to_25_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode_11_to_17_fptr      =  &ihevc_hbd_intra_pred_luma_mode_11_to_17_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode_19_to_25_fptr      =  &ihevc_hbd_intra_pred_luma_mode_19_to_25_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_luma_dc_fptr                 =  &ihevc_hbd_intra_pred_luma_dc_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_luma_horz_fptr               =  &ihevc_hbd_intra_pred_luma_horz_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode2_fptr              =  &ihevc_hbd_intra_pred_luma_mode2_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode_18_34_fptr         =  &ihevc_hbd_intra_pred_luma_mode_18_34_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode_27_to_33_fptr      =  &ihevc_hbd_intra_pred_luma_mode_27_to_33_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_luma_mode_3_to_9_fptr        =  &ihevc_hbd_intra_pred_luma_mode_3_to_9_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_luma_planar_fptr             =  &ihevc_hbd_intra_pred_luma_planar_neonintr;
    ps_func_selector->ihevc_hbd_intra_pred_luma_ver_fptr                =  &ihevc_hbd_intra_pred_luma_ver_neonintr;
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
    ps_func_selector->ihevc_itrans_recon_4x4_ttype1_fptr                =  &ihevc_itrans_recon_4x4_ttype1_a9q;
    ps_func_selector->ihevc_itrans_recon_4x4_fptr                       =  &ihevc_itrans_recon_4x4_a9q;
    ps_func_selector->ihevc_itrans_recon_8x8_fptr                       =  &ihevc_itrans_recon_8x8_a9q;
    ps_func_selector->ihevc_itrans_recon_16x16_fptr                     =  &ihevc_itrans_recon_16x16_a9q;
    ps_func_selector->ihevc_itrans_recon_32x32_fptr                     =  &ihevc_itrans_recon_32x32_a9q;
    ps_func_selector->ihevc_chroma_itrans_recon_4x4_fptr                =  &ihevc_chroma_itrans_recon_4x4_neonintr;
    ps_func_selector->ihevc_chroma_itrans_recon_8x8_fptr                =  &ihevc_chroma_itrans_recon_8x8_neonintr;
    ps_func_selector->ihevc_chroma_itrans_recon_16x16_fptr              =  &ihevc_chroma_itrans_recon_16x16_neonintr;
    ps_func_selector->ihevc_chroma_itrans_recon_32x32_fptr              =  &ihevc_chroma_itrans_recon_32x32_neonintr;
    ps_func_selector->ihevc_recon_4x4_ttype1_fptr                       =  &ihevc_recon_4x4_ttype1;
    ps_func_selector->ihevc_recon_4x4_fptr                              =  &ihevc_recon_4x4;
    ps_func_selector->ihevc_recon_8x8_fptr                              =  &ihevc_recon_8x8;
    ps_func_selector->ihevc_recon_16x16_fptr                            =  &ihevc_recon_16x16;
    ps_func_selector->ihevc_recon_32x32_fptr                            =  &ihevc_recon_32x32;
    ps_func_selector->ihevc_chroma_recon_4x4_fptr                       =  &ihevc_chroma_recon_4x4;
    ps_func_selector->ihevc_chroma_recon_8x8_fptr                       =  &ihevc_chroma_recon_8x8;
    ps_func_selector->ihevc_chroma_recon_16x16_fptr                     =  &ihevc_chroma_recon_16x16;
    ps_func_selector->ihevc_chroma_recon_32x32_fptr                     =  &ihevc_chroma_recon_32x32;
    ps_func_selector->ihevc_memset_16bit_mul_8_fptr                     =  &ihevc_memset_16bit_mul_8_a9q;
    ps_func_selector->ihevc_memset_16bit_fptr                           =  &ihevc_memset_16bit_a9q;
    ps_func_selector->ihevc_pad_left_luma_fptr                          =  &ihevc_pad_left_luma_a9q;
    ps_func_selector->ihevc_pad_left_chroma_fptr                        =  &ihevc_pad_left_chroma_a9q;
    ps_func_selector->ihevc_pad_right_luma_fptr                         =  &ihevc_pad_right_luma_a9q;
    ps_func_selector->ihevc_pad_right_chroma_fptr                       =  &ihevc_pad_right_chroma_a9q;
    ps_func_selector->ihevc_pad_top_fptr                                =  &ihevc_pad_top_neonintr;
    ps_func_selector->ihevc_pad_bottom_fptr                             =  &ihevc_pad_bottom_neonintr;
    ps_func_selector->ihevc_pad_horz_luma_fptr                          =  &ihevc_pad_horz_luma;
    ps_func_selector->ihevc_pad_horz_chroma_fptr                        =  &ihevc_pad_horz_chroma;
    ps_func_selector->ihevc_pad_vert_fptr                               =  &ihevc_pad_vert;
    ps_func_selector->ihevc_hbd_pad_left_luma_fptr                      =  &ihevc_hbd_pad_left_luma_neonintr;
    ps_func_selector->ihevc_hbd_pad_left_chroma_fptr                    =  &ihevc_hbd_pad_left_chroma_neonintr;
    ps_func_selector->ihevc_hbd_pad_right_luma_fptr                     =  &ihevc_hbd_pad_right_luma_neonintr;
    ps_func_selector->ihevc_hbd_pad_right_chroma_fptr                   =  &ihevc_hbd_pad_right_chroma_neonintr;
    ps_func_selector->ihevc_hbd_pad_top_fptr                            =  &ihevc_hbd_pad_top_neonintr;
    ps_func_selector->ihevc_hbd_pad_bottom_fptr                         =  &ihevc_hbd_pad_bottom_neonintr;
    ps_func_selector->ihevc_hbd_pad_horz_luma_fptr                      =  &ihevc_hbd_pad_horz_luma;
    ps_func_selector->ihevc_hbd_pad_horz_chroma_fptr                    =  &ihevc_hbd_pad_horz_chroma;
    ps_func_selector->ihevc_hbd_pad_vert_fptr                           =  &ihevc_hbd_pad_vert;
    ps_func_selector->ihevc_weighted_pred_bi_fptr                       =  &ihevc_weighted_pred_bi_a9q;
    ps_func_selector->ihevc_weighted_pred_bi_default_fptr               =  &ihevc_weighted_pred_bi_default_a9q;
    ps_func_selector->ihevc_weighted_pred_uni_fptr                      =  &ihevc_weighted_pred_uni_a9q;
    ps_func_selector->ihevc_weighted_pred_chroma_bi_fptr                =  &ihevc_weighted_pred_chroma_bi_neonintr;
    ps_func_selector->ihevc_weighted_pred_chroma_bi_default_fptr        =  &ihevc_weighted_pred_chroma_bi_default_neonintr;
    ps_func_selector->ihevc_weighted_pred_chroma_uni_fptr               =  &ihevc_weighted_pred_chroma_uni_neonintr;
    ps_func_selector->ihevc_sao_band_offset_luma_fptr                   =  &ihevc_sao_band_offset_luma_a9q;
    ps_func_selector->ihevc_sao_band_offset_chroma_fptr                 =  &ihevc_sao_band_offset_chroma_a9q;
    ps_func_selector->ihevc_sao_edge_offset_class0_fptr                 =  &ihevc_sao_edge_offset_class0_a9q;
    ps_func_selector->ihevc_sao_edge_offset_class0_chroma_fptr          =  &ihevc_sao_edge_offset_class0_chroma_a9q;
    ps_func_selector->ihevc_sao_edge_offset_class1_fptr                 =  &ihevc_sao_edge_offset_class1_a9q;
    ps_func_selector->ihevc_sao_edge_offset_class1_chroma_fptr          =  &ihevc_sao_edge_offset_class1_chroma_a9q;
    ps_func_selector->ihevc_sao_edge_offset_class2_fptr                 =  &ihevc_sao_edge_offset_class2_a9q;
    ps_func_selector->ihevc_sao_edge_offset_class2_chroma_fptr          =  &ihevc_sao_edge_offset_class2_chroma_a9q;
    ps_func_selector->ihevc_sao_edge_offset_class3_fptr                 =  &ihevc_sao_edge_offset_class3_a9q;
    ps_func_selector->ihevc_sao_edge_offset_class3_chroma_fptr          =  &ihevc_sao_edge_offset_class3_chroma_a9q;
    ps_func_selector->ihevc_hbd_sao_band_offset_luma_fptr               =  &ihevc_hbd_sao_band_offset_luma_neonintr;
    ps_func_selector->ihevc_hbd_sao_band_offset_chroma_fptr             =  &ihevc_hbd_sao_band_offset_chroma_neonintr;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class0_fptr             =  &ihevc_hbd_sao_edge_offset_class0_neonintr;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class0_chroma_fptr      =  &ihevc_hbd_sao_edge_offset_class0_chroma_neonintr;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class1_fptr             =  &ihevc_hbd_sao_edge_offset_class1_neonintr;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class1_chroma_fptr      =  &ihevc_hbd_sao_edge_offset_class1_chroma_neonintr;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class2_fptr             =  &ihevc_hbd_sao_edge_offset_class2_neonintr;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class2_chroma_fptr      =  &ihevc_hbd_sao_edge_offset_class2_chroma_neonintr;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class3_fptr             =  &ihevc_hbd_sao_edge_offset_class3_neonintr;
    ps_func_selector->ihevc_hbd_sao_edge_offset_class3_chroma_fptr      =  &ihevc_hbd_sao_edge_offset_class3_chroma_neonintr;
    ps_func_selector->ihevc_hbd_deblk_luma_vert_fptr                    =  &ihevc_hbd_deblk_luma_vert_neonintr;
    ps_func_selector->ihevc_hbd_deblk_luma_horz_fptr                    =  &ihevc_hbd_deblk_luma_horz_neonintr;
    ps_func_selector->ihevc_hbd_deblk_chroma_vert_fptr                  =  &ihevc_hbd_deblk_chroma_vert_neonintr;
    ps_func_selector->ihevc_hbd_deblk_chroma_horz_fptr                  =  &ihevc_hbd_deblk_chroma_horz_neonintr;
    ps_func_selector->ihevc_hbd_deblk_422chroma_vert_fptr               =  &ihevc_hbd_deblk_chroma_vert_neonintr;
    ps_func_selector->ihevc_hbd_deblk_422chroma_horz_fptr               =  &ihevc_hbd_deblk_chroma_horz_neonintr;
    ps_func_selector->ihevc_hbd_itrans_recon_4x4_ttype1_fptr            =  &ihevc_hbd_itrans_recon_4x4_ttype1_neonintr;
    ps_func_selector->ihevc_hbd_itrans_recon_4x4_fptr                   =  &ihevc_hbd_itrans_recon_4x4_neonintr;
    ps_func_selector->ihevc_hbd_itrans_recon_8x8_fptr                   =  &ihevc_hbd_itrans_recon_8x8_neonintr;
    ps_func_selector->ihevc_hbd_itrans_recon_16x16_fptr                 =  &ihevc_hbd_itrans_recon_16x16_neonintr;
    ps_func_selector->ihevc_hbd_itrans_recon_32x32_fptr                 =  &ihevc_hbd_itrans_recon_32x32_neonintr;
    ps_func_selector->ihevc_hbd_chroma_itrans_recon_4x4_fptr            =  &ihevc_hbd_chroma_itrans_recon_4x4_neonintr;
    ps_func_selector->ihevc_hbd_chroma_itrans_recon_8x8_fptr            =  &ihevc_hbd_chroma_itrans_recon_8x8_neonintr;
    ps_func_selector->ihevc_hbd_chroma_itrans_recon_16x16_fptr          =  &ihevc_hbd_chroma_itrans_recon_16x16_neonintr;
    ps_func_selector->ihevc_hbd_chroma_itrans_recon_32x32_fptr          =  &ihevc_hbd_chroma_itrans_recon_32x32_neonintr;
    ps_func_selector->ihevc_hbd_recon_4x4_ttype1_fptr                   =  &ihevc_hbd_recon_4x4_ttype1;
    ps_func_selector->ihevc_hbd_recon_4x4_fptr                          =  &ihevc_hbd_recon_4x4;
    ps_func_selector->ihevc_hbd_recon_8x8_fptr                          =  &ihevc_hbd_recon_8x8;
    ps_func_selector->ihevc_hbd_recon_16x16_fptr                        =  &ihevc_hbd_recon_16x16;
    ps_func_selector->ihevc_hbd_recon_32x32_fptr                        =  &ihevc_hbd_recon_32x32;
    ps_func_selector->ihevc_hbd_chroma_recon_4x4_fptr                   =  &ihevc_hbd_chroma_recon_4x4;
    ps_func_selector->ihevc_hbd_chroma_recon_8x8_fptr                   =  &ihevc_hbd_chroma_recon_8x8;
    ps_func_selector->ihevc_hbd_chroma_recon_16x16_fptr                 =  &ihevc_hbd_chroma_recon_16x16;
    ps_func_selector->ihevc_hbd_chroma_recon_32x32_fptr                 =  &ihevc_hbd_chroma_recon_32x32;
    ps_func_selector->ihevc_hbd_inter_pred_luma_copy_fptr               =  &ihevc_hbd_inter_pred_luma_copy_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_luma_horz_fptr               =  &ihevc_hbd_inter_pred_luma_horz_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_luma_vert_fptr               =  &ihevc_hbd_inter_pred_luma_vert_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_luma_copy_w16out_fptr        =  &ihevc_hbd_inter_pred_luma_copy_w16out_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_luma_horz_w16out_fptr        =  &ihevc_hbd_inter_pred_luma_horz_w16out_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_luma_vert_w16out_fptr        =  &ihevc_hbd_inter_pred_luma_vert_w16out_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_luma_vert_w16inp_fptr        =  &ihevc_hbd_inter_pred_luma_vert_w16inp_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_luma_vert_w16inp_w16out_fptr =  &ihevc_hbd_inter_pred_luma_vert_w16inp_w16out_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_copy_fptr             =  &ihevc_hbd_inter_pred_chroma_copy_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_horz_fptr             =  &ihevc_hbd_inter_pred_chroma_horz_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_vert_fptr             =  &ihevc_hbd_inter_pred_chroma_vert_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_copy_w16out_fptr      =  &ihevc_hbd_inter_pred_chroma_copy_w16out_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_horz_w16out_fptr      =  &ihevc_hbd_inter_pred_chroma_horz_w16out_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_vert_w16out_fptr      =  &ihevc_hbd_inter_pred_chroma_vert_w16out_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_vert_w16inp_fptr      =  &ihevc_hbd_inter_pred_chroma_vert_w16inp_neonintr;
    ps_func_selector->ihevc_hbd_inter_pred_chroma_vert_w16inp_w16out_fptr =  &ihevc_hbd_inter_pred_chroma_vert_w16inp_w16out_neonintr;
    ps_func_selector->ihevc_hbd_weighted_pred_uni_fptr                  =  &ihevc_hbd_weighted_pred_uni_neonintr;
    ps_func_selector->ihevc_hbd_weighted_pred_bi_fptr                   =  &ihevc_hbd_weighted_pred_bi_neonintr;
    ps_func_selector->ihevc_hbd_weighted_pred_bi_default_fptr           =  &ihevc_hbd_weighted_pred_bi_default_neonintr;
    ps_func_selector->ihevc_hbd_weighted_pred_chroma_uni_fptr           =  &ihevc_hbd_weighted_pred_chroma_uni_neonintr;
    ps_func_selector->ihevc_hbd_weighted_pred_chroma_bi_fptr            =  &ihevc_hbd_weighted_pred_chroma_bi_neonintr;
    ps_func_selector->ihevc_hbd_weighted_pred_chroma_bi_default_fptr    =  &ihevc_hbd_weighted_pred_chroma_bi_default_neonintr;
}
