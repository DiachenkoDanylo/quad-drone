package com.diachenko.quad_drone_server;

import java.util.concurrent.atomic.AtomicReference;
import org.springframework.stereotype.Service;


@Service
public class FrameBuffer {

    private final AtomicReference<byte[]> frame = new AtomicReference<>();

    public FrameBuffer() {
    }

    public void updateFrame(byte[] newFrame) {
        frame.set(newFrame);
    }

    public byte[] getFrame() {
        return frame.get();
    }
}
