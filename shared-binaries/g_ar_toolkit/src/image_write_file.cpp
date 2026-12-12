#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <exception>
#include <set>

#include "g_ar_toolkit/lv_interop/lv_error.hpp"
#include "g_ar_toolkit/lv_interop/lv_str.hpp"
#include "g_ar_toolkit/lv_interop/lv_image.hpp"
#include "g_ar_toolkit/lv_interop/lv_enums.hpp"
#include "g_ar_toolkit_export.h"

using namespace g_ar_toolkit;
using namespace lv_interop;

using LV_ImWriteFlagHandle_t = LV_1DArrayHandle_t<LV_EnumImWriteFlags_t::LV_ImWriteKeyValue_t>;

extern "C"
{
    G_AR_TOOLKIT_EXPORT LV_MgErr_t g_ar_tk_image_write_file(
        LV_ErrorClusterPtr_t error_cluster_ptr,
        LV_StringHandle_t path_string_handle,
        LV_EDVRReferencePtr_t src_edvr_ref_ptr,
        LV_BooleanPtr_t save_alpha_ptr,
        LV_ImWriteFlagHandle_t flags_handle
    )
    {
        try
        {
            lv_image src(src_edvr_ref_ptr, true);

            bool success;

            if (src.is_bgra() && *save_alpha_ptr || src.is_greyscale())
            {
                // colour and write ARGB or greyscale
                success = cv::imwrite(path_string_handle, src, LV_EnumImWriteFlags_t::pairs_as_vector(flags_handle));
            }
            else
            {

                cv::Mat bgr(src.size(), CV_8UC3);
                cv::cvtColor(src, bgr, cv::COLOR_BGRA2BGR);

                success = cv::imwrite(path_string_handle, bgr, LV_EnumImWriteFlags_t::pairs_as_vector(flags_handle));
            }

            if (!success)
            {
                throw std::invalid_argument("Unable to write file to \"" + std::string(path_string_handle) + "\".");
            }
        }
        catch (...)
        {
            error_cluster_ptr.copy_from_exception(std::current_exception(), __func__);
        }

        return LV_ERR_noError;
    }

    G_AR_TOOLKIT_EXPORT LV_MgErr_t g_ar_tk_image_write_file_buffer(
        LV_ErrorClusterPtr_t error_cluster_ptr,
        LV_StringHandle_t extension_handle,
        LV_EDVRReferencePtr_t src_edvr_ref_ptr,
        LV_BooleanPtr_t write_alpha_ptr,
        LV_ImWriteFlagHandle_t flags_handle,
        LV_StringHandle_t buffer_handle
    )
    {
        try
        {
            lv_image src(src_edvr_ref_ptr, true);

            bool success;
            std::vector<uchar> buffer;


            if (src.is_bgra() && *write_alpha_ptr || src.is_greyscale())
            {
                // colour and write ARGB or greyscale
                success = cv::imencode(extension_handle, src, buffer, LV_EnumImWriteFlags_t::pairs_as_vector(flags_handle));
            }
            else
            {

                cv::Mat bgr(src.size(), CV_8UC3);
                cv::cvtColor(src, bgr, cv::COLOR_BGRA2BGR);

                success = cv::imencode(extension_handle, bgr, buffer, LV_EnumImWriteFlags_t::pairs_as_vector(flags_handle));
            }

            if (!success)
            {
                throw std::invalid_argument("Unable to encode the source image to buffer.");
            }

            buffer_handle.copy_memory_from(buffer);
        }
        catch (...)
        {
            error_cluster_ptr.copy_from_exception(std::current_exception(), __func__);
        }

        return LV_ERR_noError;
    }
}