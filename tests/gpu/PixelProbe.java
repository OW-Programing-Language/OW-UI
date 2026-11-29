package org.owui.test;

import dev.oreo.RuntimeExtension;
import java.nio.ByteBuffer;
import java.util.List;
import org.lwjgl.BufferUtils;
import static org.lwjgl.opengl.GL33.*;

public final class PixelProbe implements RuntimeExtension {
    public boolean supports(String operation) {
        return operation.equals("owui.test.pixel");
    }

    public Object invoke(String operation, List<Object> args) {
        if (!supports(operation) || args.size() != 5)
            throw new IllegalArgumentException("Expected x,y,r,g,b");
        int x = ((Number) args.get(0)).intValue();
        int y = ((Number) args.get(1)).intValue();
        ByteBuffer pixel = BufferUtils.createByteBuffer(4);
        glReadBuffer(GL_BACK);
        glFinish();
        // Test window is 320x240; OW coordinates are top-left.
        glReadPixels(x, 239 - y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
        for (int i = 0; i < 3; i++) {
            int expected = ((Number) args.get(i + 2)).intValue();
            if (Math.abs((pixel.get(i) & 255) - expected) > 3)
                throw new AssertionError("Unexpected UI pixel at " + x + "," + y
                    + ": channel " + i + " expected " + expected + " actual " + (pixel.get(i) & 255));
        }
        return 1;
    }
}
