#include <iostream>
#include <gst/gst.h>
#include <cuda_runtime.h>
#include "kernel.h"

struct VideoInfo {
    int width;
    int height;
    int stride;
    uint8_t *d_data;
    size_t d_capacity;
};

static void cb_caps_notify(GObject *object, GParamSpec *pspec, gpointer user_data) {
    VideoInfo *vinfo = static_cast<VideoInfo*>(user_data);
    GstPad *pad = GST_PAD(object);
    GstCaps *caps = gst_pad_get_current_caps(pad);
    if (caps) {
        GstStructure *structure = gst_caps_get_structure(caps, 0);
        gst_structure_get_int(structure, "width", &vinfo->width);
        gst_structure_get_int(structure, "height", &vinfo->height);
        vinfo->stride = vinfo->width * 4;
        size_t new_size = vinfo->stride * vinfo->height;
        if (new_size > vinfo->d_capacity) {
            if (vinfo->d_data) cudaFree(vinfo->d_data);
            cudaMalloc((void**)&vinfo->d_data, new_size);
            vinfo->d_capacity = new_size;
        }
        gst_caps_unref(caps);
    }
}

static GstPadProbeReturn cb_have_data(GstPad *pad, GstPadProbeInfo *info, gpointer user_data) {
    GstBuffer *buffer = GST_PAD_PROBE_INFO_BUFFER(info);
    VideoInfo *vinfo = static_cast<VideoInfo*>(user_data);
    if (!vinfo->d_data) return GST_PAD_PROBE_OK;
    GstMapInfo map;
    if (gst_buffer_map(buffer, &map, GST_MAP_READWRITE)) {
        cudaMemcpy(vinfo->d_data, map.data, map.size, cudaMemcpyHostToDevice);
        launch_split_screen_kernel(vinfo->d_data, vinfo->width, vinfo->height, vinfo->stride);
        cudaDeviceSynchronize();
        cudaMemcpy(map.data, vinfo->d_data, map.size, cudaMemcpyDeviceToHost);
        gst_buffer_unmap(buffer, &map);
    }
    return GST_PAD_PROBE_OK;
}

int main(int argc, char *argv[]) {
    gst_init(&argc, &argv);
    VideoInfo vinfo = {0, 0, 0, nullptr, 0};

    // Revert to autovideosink so WSLg handles it naturally
    const char* pipeline_str = 
        "filesrc location=video/video.mp4 ! decodebin ! videoconvert ! "
        "video/x-raw,format=RGBA ! identity name=probe ! videoconvert ! "
        "autovideosink";

    GstElement *pipeline = gst_parse_launch(pipeline_str, NULL);
    GstElement *probe_elem = gst_bin_get_by_name(GST_BIN(pipeline), "probe");
    GstPad *srcpad = gst_element_get_static_pad(probe_elem, "src");
    gst_pad_add_probe(srcpad, GST_PAD_PROBE_TYPE_BUFFER, cb_have_data, &vinfo, NULL);
    
    GstPad *sinkpad = gst_element_get_static_pad(probe_elem, "sink");
    g_signal_connect(sinkpad, "notify::caps", G_CALLBACK(cb_caps_notify), &vinfo);

    gst_element_set_state(pipeline, GST_STATE_PLAYING);

    GstBus *bus = gst_element_get_bus(pipeline);
    gst_bus_timed_pop_filtered(bus, GST_CLOCK_TIME_NONE, (GstMessageType)(GST_MESSAGE_ERROR | GST_MESSAGE_EOS));

    gst_element_set_state(pipeline, GST_STATE_NULL);
    if (vinfo.d_data) cudaFree(vinfo.d_data);
    
    gst_object_unref(srcpad);
    gst_object_unref(sinkpad);
    gst_object_unref(probe_elem);
    gst_object_unref(pipeline);
    gst_object_unref(bus);
    return 0;
}
