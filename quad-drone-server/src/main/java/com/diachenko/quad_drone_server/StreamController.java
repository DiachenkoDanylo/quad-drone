package com.diachenko.quad_drone_server;

import org.springframework.web.bind.annotation.*;
import jakarta.servlet.http.HttpServletResponse;
import java.io.IOException;
import java.io.OutputStream;


@RestController
public class StreamController {

    private final FrameBuffer frameBuffer;

    public StreamController(FrameBuffer frameBuffer) {
        this.frameBuffer = frameBuffer;
    }
    
    @PostMapping(value = "/frame", consumes = "application/octet-stream")
    public void receiveFrame(@RequestBody byte[] frame) {
        frameBuffer.updateFrame(frame);
    }
    @GetMapping("/video")
    public void stream(HttpServletResponse response) throws IOException {
    
        response.setContentType("multipart/x-mixed-replace;boundary=frame");
    
        OutputStream out = response.getOutputStream();
    
        while (!Thread.currentThread().isInterrupted()) {
    
            byte[] frame = frameBuffer.getFrame();
            if (frame == null) continue;
    
            out.write(("--frame\r\n").getBytes());
            out.write(("Content-Type: image/jpeg\r\n\r\n").getBytes());
            out.write(frame);
            out.write("\r\n".getBytes());
            out.flush();
        }
    }
}
