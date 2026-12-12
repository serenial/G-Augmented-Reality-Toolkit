#include <opencv2/calib3d.hpp>

#include "g_ar_toolkit/lv_interop/lv_enums.hpp"

using namespace g_ar_toolkit;
using namespace lv_interop;

LV_EnumCVBoarderType_t::operator cv::BorderTypes() const
{
    const cv::BorderTypes types[] = {
        cv::BorderTypes::BORDER_CONSTANT,
        cv::BorderTypes::BORDER_REPLICATE,
        cv::BorderTypes::BORDER_REFLECT,
        cv::BorderTypes::BORDER_WRAP,
        cv::BorderTypes::BORDER_TRANSPARENT,
        cv::BorderTypes::BORDER_DEFAULT,
        cv::BorderTypes::BORDER_ISOLATED};

    if (m_value < lv_interop::size(types))
    {
        return types[m_value];
    }

    throw std::out_of_range("The supplied value for the Border Type does not map to a valid OpenCV value.");
}

LV_EnumCVInterpolationFlag_t::operator cv::InterpolationFlags() const
{
    const cv::InterpolationFlags flags[] = {
        cv::InterpolationFlags::INTER_NEAREST,
        cv::InterpolationFlags::INTER_LINEAR,
        cv::InterpolationFlags::INTER_CUBIC,
        cv::InterpolationFlags::INTER_AREA,
        cv::InterpolationFlags::INTER_LANCZOS4,
        cv::InterpolationFlags::INTER_LINEAR_EXACT,
        cv::InterpolationFlags::INTER_NEAREST_EXACT,
        cv::InterpolationFlags::INTER_MAX};

    if (m_value < lv_interop::size(flags))
    {
        return flags[m_value];
    }

    throw std::out_of_range("The supplied value for the Interpolation Flag does not map to a valid OpenCV value.");
}

LV_EnumImWriteFlags_t::operator cv::ImwriteFlags() const
{
    const cv::ImwriteFlags flags[] = {
        cv::IMWRITE_JPEG_QUALITY,
        cv::IMWRITE_JPEG_PROGRESSIVE,
        cv::IMWRITE_JPEG_OPTIMIZE,
        cv::IMWRITE_JPEG_RST_INTERVAL,
        cv::IMWRITE_JPEG_LUMA_QUALITY,
        cv::IMWRITE_JPEG_CHROMA_QUALITY,
        cv::IMWRITE_PNG_COMPRESSION,
        cv::IMWRITE_PNG_STRATEGY,
        cv::IMWRITE_PNG_BILEVEL,
        cv::IMWRITE_PXM_BINARY,
        cv::IMWRITE_EXR_TYPE,
        cv::IMWRITE_WEBP_QUALITY,
        cv::IMWRITE_PAM_TUPLETYPE,
        cv::IMWRITE_TIFF_RESUNIT,
        cv::IMWRITE_TIFF_XDPI,
        cv::IMWRITE_TIFF_YDPI,
        cv::IMWRITE_TIFF_COMPRESSION,
        cv::IMWRITE_JPEG2000_COMPRESSION_X1000};

    if (m_value < lv_interop::size(flags))
    {
        return flags[m_value];
    }

    throw std::out_of_range("The supplied value for the Interpolation Flag does not map to a valid OpenCV value.");
}

std::vector<int> LV_EnumImWriteFlags_t::pairs_as_vector(LV_1DArrayHandle_t<LV_EnumImWriteFlags_t::LV_ImWriteKeyValue_t> handle)
{
    std::vector<int> vec;
    
    for(const auto &e : handle){
        vec.push_back(e.m_key);
        vec.push_back(e.m_value);
    }

    return vec;
}