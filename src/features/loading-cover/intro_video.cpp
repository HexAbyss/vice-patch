#include "intro_video.h"
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <shlwapi.h>
#include <cstring>


namespace vp::loading_cover::video {
namespace {
IMFSourceReader* g_reader;
std::vector<uint32_t> g_pix;
int g_w, g_h;
double g_len, g_at = -1;
bool g_ended, g_mf, g_co;

template <class T> void release(T*& p) { if (p) { p->Release(); p = nullptr; } }
}  // namespace

bool open() {
    if (g_reader) return true;
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    g_co = SUCCEEDED(co);
    if (FAILED(MFStartup(MF_VERSION, MFSTARTUP_LITE))) return false;
    g_mf = true;
    IStream* stream = SHCreateMemStream(kData, kSize);
    IMFByteStream* bytes = nullptr;
    IMFAttributes* attr = nullptr;
    IMFMediaType* want = nullptr;
    bool ok = false;
    if (stream && SUCCEEDED(MFCreateMFByteStreamOnStream(stream, &bytes)) && SUCCEEDED(MFCreateAttributes(&attr, 1)) &&
        SUCCEEDED(attr->SetUINT32(MF_SOURCE_READER_ENABLE_VIDEO_PROCESSING, TRUE)) &&
        SUCCEEDED(MFCreateSourceReaderFromByteStream(bytes, attr, &g_reader)) && SUCCEEDED(MFCreateMediaType(&want))) {
        want->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
        want->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_RGB32);
        g_reader->SetStreamSelection(MF_SOURCE_READER_ALL_STREAMS, FALSE);
        g_reader->SetStreamSelection(MF_SOURCE_READER_FIRST_VIDEO_STREAM, TRUE);
        if (SUCCEEDED(g_reader->SetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM, nullptr, want))) {
            IMFMediaType* got = nullptr;
            UINT32 w = 0, h = 0;
            if (SUCCEEDED(g_reader->GetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM, &got)) && SUCCEEDED(MFGetAttributeSize(got, MF_MT_FRAME_SIZE, &w, &h)) && w && h && w <= 4096 && h <= 4096) {
                g_w = (int)w; g_h = (int)h;
                PROPVARIANT v;
                PropVariantInit(&v);
                if (SUCCEEDED(g_reader->GetPresentationAttribute(MF_SOURCE_READER_MEDIASOURCE, MF_PD_DURATION, &v)) && v.vt == VT_UI8) g_len = v.uhVal.QuadPart / 1e7;
                PropVariantClear(&v);
                ok = g_len > 0.1;
            }
            release(got);
        }
    }
    release(want); release(attr); release(bytes); release(stream);
    if (!ok) close();
    return ok;
}

double length() { return g_reader ? g_len : 0; }

void rewind() {
    PROPVARIANT v;
    PropVariantInit(&v);
    v.vt = VT_I8;
    v.hVal.QuadPart = 0;
    if (g_reader) g_reader->SetCurrentPosition(GUID_NULL, v);
    g_at = -1; g_ended = false;
}

bool frame(double t, const uint32_t*& pixels, int& w, int& h) {
    if (!g_reader) return false;
    // Read on until the frame that is on screen at `t`. The clip is only read forward; when `t` has gone round to the start again it is wound back.
    if (t + 0.1 < g_at) rewind();
    while (!g_ended && g_at * 1.0 < t) {
        DWORD flags = 0;
        LONGLONG ts = 0;
        IMFSample* sample = nullptr;
        if (FAILED(g_reader->ReadSample(MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0, nullptr, &flags, &ts, &sample))) { g_ended = true; break; }
        if (flags & MF_SOURCE_READERF_ENDOFSTREAM) g_ended = true;
        if (sample) {
            IMFMediaBuffer* buf = nullptr;
            if (SUCCEEDED(sample->ConvertToContiguousBuffer(&buf))) {
                BYTE* p = nullptr;
                DWORD len = 0;
                if (SUCCEEDED(buf->Lock(&p, nullptr, &len)) && len >= (DWORD)(g_w * g_h * 4)) {
                    g_pix.resize((size_t)g_w * g_h);
                    memcpy(g_pix.data(), p, (size_t)g_w * g_h * 4);
                    for (uint32_t& px : g_pix) px |= 0xFF000000u;
                    g_at = ts / 1e7;
                    buf->Unlock();
                }
            }
            release(buf);
            sample->Release();
        }
    }
    if (g_pix.empty()) return false;
    pixels = g_pix.data(); w = g_w; h = g_h;
    return true;
}

void close() {
    release(g_reader);
    g_pix.clear(); g_pix.shrink_to_fit();
    g_at = -1; g_ended = false; g_len = 0;
    if (g_mf) { MFShutdown(); g_mf = false; }
    if (g_co) { CoUninitialize(); g_co = false; }
}
}  // namespace vp::loading_cover::video
