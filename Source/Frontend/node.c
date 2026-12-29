#include "Data/Gfxdata/event_handler_code_targets.h"
#include "Data/Ui/type_text_event_table.h"
#include "Frontend/archivedata.h"
#include "Menu/Gfx/image.h"
#include "Resmgr/resmgr_stream_callbacks.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Ui/Quag/N64_Eng.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Frontend/layout.h"
struct OwnedImage;
#include "Image/frontend_configureownedimage.h"
#include "Ui/smp.h"
#include "types.h"
#include "Ui/XFiles/x_stdio.h"
#include "Common/widget_texture_retention.h"
#include "Node/node_configurescrolledtablecell.h"
#include "Common/widget_tree.h"
#include "Frontend/text_render.h"
struct TextWidget;
#include "Frontend/widget_layouts.h"
#include "Preview/preview.h"
#include "Frontend/node.h"
#include "Frontend/image.h"
#include "Frontend/widget.h"

struct DraftWidget;
void Widget_DrawWidget(struct DraftWidget *widget, sm_dldc args);

/* unit FRONTEND_OPENRESOURCEARCHIVE_DATA.CPP */
const unsigned char s_frontendResourceBinaryReadModeStorage[] = {
    0x72, 0x62, 0x00,
#if defined(VERSION_EU_X)
    /* Retained suffix at 800E88F3, in this same object's next section. */
    0xF4, 0x00, 0x43, 0xD5, 0x14, 0x00, 0x43, 0xD5, 0x04, 0x00, 0x43, 0xD5, 0x34,
#endif
#if defined(VERSION_EU)
    0x4B,
#endif
#if defined(VERSION_US_REV1)
    0xC4,
#endif
};

#if defined(VERSION_DE)
char k_FrontendOpenresourcearchiveEncodedBytes[13] =
    "s : %d ]\012\000\000\000\000";
#endif

/* unit S_TYPETEXT.CPP */
#if defined(VERSION_US)
TypeTextEventTable s_typeText = {
    {
        { 5, 30000, g_selectPreviousGridRowHandlerAddress },
        { 6, 30000, g_selectNextGridRowHandlerAddress },
        { 7, 30000, g_selectPreviousGridColumnHandlerAddress },
        { 8, 30000, g_selectNextGridColumnHandlerAddress },
        { 0xE03, 30000, g_eventHandlerCodeTargetIdE03 },
        { 0, 0, 0 },
    },
    "T_TYPE_F",
};
#endif

/* unit NODE_REPLACEWIDGETLINKS.CPP */

/**
 * Looks up a widget by resource id anywhere in a widget tree.
 * @behavior Walks the sibling list from root, searching each widget's children before moving to the next sibling,
 *     and stops at the first match. Changes nothing.
 * @param root first widget of the sibling list to search; MAY be null.
 * @param identifier resource id to look for; only the low 16 bits are used.
 * @return the first matching widget in depth first order, or null when none matches.
 */
MenuWidget *Node_FindWidgetByResourceId(void *root, s32 identifier) {
    MenuWidget *node = root;
    u16 id = identifier;
    MenuWidget *found = 0;

    while (node != 0 && found == 0) {
        if (node->resource == id) {
            found = node;
        }
        if (found == 0 && node->child != 0) {
            found = Node_FindWidgetByResourceId(node->child, id);
        }
        node = node->sibling;
    }
    return found;
}

/**
 * Looks up the widget whose next sibling carries a given id, so that the sibling list can be relinked.
 * @behavior Walks the sibling list from node, testing each widget's next sibling and then searching its children
 *     depth first. Changes nothing.
 * @param node first widget of the sibling list to search; MAY be null.
 * @param id resource id of the widget whose predecessor is wanted; only the low 16 bits are used.
 * @return the sibling just before the match, or null. A first child has no predecessor and is never reported as
 *     one.
 */
struct Tree *Node_FindWidgetPredecessor(struct Tree *node, s32 id) {
    s32 childId;
    struct Tree *found = 0;

    childId = id;
    while (node != 0 && found == 0) {
        if (node->next != 0 && node->next->id == (u16)id) {
            found = node;
        }
        if (found == 0 && node->child != 0) {
            found = Node_FindWidgetPredecessor(node->child, (u16)childId);
        }
        node = node->next;
    }
    return found;
}

/**
 * Repoints every tree link from one widget to its replacement throughout a widget tree.
 * @behavior Recurses over siblings and children. Rewrites each parent, next sibling and first child link that
 *     names oldWidget to newWidget. When the walk reaches oldWidget itself, copies its three links into newWidget.
 * @param node first widget to scan; MAY be null.
 * @param parent passed down the sibling recursion; no link is read from or written through it.
 * @param oldWidget widget being replaced; it MUST be in the scanned tree for newWidget to inherit its links.
 * @param newWidget widget that takes its place; it MUST NOT be null when oldWidget is in the tree.
 */
void Node_ReplaceWidgetLinks(NodeFrontendReplaceWidgetLinks *node, NodeFrontendReplaceWidgetLinks *parent, NodeFrontendReplaceWidgetLinks *oldWidget, NodeFrontendReplaceWidgetLinks *newWidget) {
    NodeFrontendReplaceWidgetLinks *nextSibling;
    NodeFrontendReplaceWidgetLinks *firstChild;
    if (node != NULL) {
        nextSibling = node->nextSibling;
        if (nextSibling != NULL) {
            Node_ReplaceWidgetLinks(nextSibling,parent,oldWidget,newWidget);
        }
        firstChild = node->firstChild;
        if (firstChild != NULL) {
            Node_ReplaceWidgetLinks(firstChild, node, oldWidget, newWidget);
        }
        if (node->parent == oldWidget) {
            node->parent = newWidget;
        }
        if (node->nextSibling == oldWidget) {
            node->nextSibling = newWidget;
        }
        if (node->firstChild == oldWidget) {
            node->firstChild = newWidget;
        }
        if (node == oldWidget) {
            newWidget->parent = (NodeFrontendReplaceWidgetLinks *) node->parent;
            newWidget->nextSibling = (NodeFrontendReplaceWidgetLinks *) node->nextSibling;
            newWidget->firstChild = (NodeFrontendReplaceWidgetLinks *) node->firstChild;
        }
    }
}

/* unit NODE_INSERTWIDGETBEFORE.CPP */
/* Links a new node into a tree just before a given node, making it the parent's first child when the given node was, and otherwise attaching it after the predecessor that Node_FindWidgetPredecessor's search finds from the parent by the given node's id. */
/**
 * Inline copy of Node_FindWidgetPredecessor used by the tree editing functions, which recurses through that
 * function for children.
 * @behavior Walks the sibling list from node and searches children depth first. Changes nothing.
 * @param node first widget to search; MAY be null.
 * @param id resource id of the sibling to find; only the low 16 bits are used.
 * @return the widget just before the match, or null when there is none.
 */
static inline struct Tree *findPredecessor(struct Tree *node, s32 id) {
    s32 childId;
    struct Tree *found = 0;

    childId = id;
    while (node != 0 && found == 0) {
        if (node->next != 0 && node->next->id == (u16)id) {
            found = node;
        }
        if (found == 0 && node->child != 0) {
            found = Node_FindWidgetPredecessor(node->child, (u16)childId);
        }
        node = node->next;
    }
    return found;
}

/**
 * Splices a new widget into the tree immediately ahead of an existing one.
 * @behavior Gives added the same parent as node, sets node as its next sibling and clears its child link. Makes
 *     added the parent's first child when node was, and otherwise links it after the predecessor found by node's
 *     id.
 * @param node widget the new one goes in front of; it MUST have a parent.
 * @param added widget to insert; its parent, next and child links are overwritten.
 * @hazard When node is not the first child and the id search finds no predecessor, a null pointer is written
 *     through.
 */
void Node_InsertWidgetBefore(struct Tree *node, struct Tree *added) {
    struct Tree *parent;

    added->next = node;
    added->parent = node->parent;
    added->child = 0;
    parent = node->parent;
    if (parent->child == node) {
        parent->child = added;
    } else {
        findPredecessor(parent, (u16)node->id)->next = added;
    }
}

/* unit FRONTEND_OPENRESOURCEARCHIVE.CPP */
/* Relocates a loaded widget list and its children from the stored base to base: for widgets
   flagged 0x10 rebases the four resource words, then by widget type clears an out-of-range image
   index (type 3), rebases the extra pointer and marks the widget 0x800 (type 2), clears the fourth
   word (type 4) or turns the three packed resource references (index and offset) into pointers,
   acquiring resources through Node_AcquireArchiveEntry and marking them in g_frontendResourceScreenFlags as needed (type 8);
   it then rebases the name (clearing it for an empty type 2 widget), the child list, which it
   relocates recursively, and the next pointer. */


/**
 * Converts the first three value words of a button widget from packed screen references into addresses.
 * @behavior Splits each nonzero word into a screen number (high 16 bits) and byte offset (low 16 bits) and
 *     replaces it with the screen's data address plus the offset. A screen that is not resident is acquired first
 *     and flagged protected in the screen flags.
 * @param widget widget whose words 0 to 2 are rewritten; they MUST still hold packed references.
 * @note A zero word is left as zero, so offset 0 of screen 0 cannot be referenced.
 */
static inline void Node_ResolveWidgetResourceReference(UiWidget *widget) {
    UiWidget *w;
    u32 index;
    s32 offset;
    s32 data;

    w = widget;
    index = (u32)(w->words[0] & 0xFFFF0000) >> 16;
    offset = w->words[0] & 0xFFFF;
    if (index != 0 || offset != 0) {
        data = Node_GetScreenData(index);
        if (data == 0) {
            Node_AcquireArchiveEntry(index);
            data = Node_GetScreenData(index);
            g_frontendResourceScreenFlags[index] |= 1;
        }
        w->words[0] = data + offset;
    }
    index = (u32)(w->words[1] & 0xFFFF0000) >> 16;
    offset = w->words[1] & 0xFFFF;
    if (index != 0 || offset != 0) {
        data = Node_GetScreenData(index);
        if (data == 0) {
            Node_AcquireArchiveEntry(index);
            data = Node_GetScreenData(index);
            g_frontendResourceScreenFlags[index] |= 1;
        }
        w->words[1] = data + offset;
    }
    index = (u32)(w->words[2] & 0xFFFF0000) >> 16;
    offset = w->words[2] & 0xFFFF;
    if (index != 0 || offset != 0) {
        data = Node_GetScreenData(index);
        if (data == 0) {
            Node_AcquireArchiveEntry(index);
            data = Node_GetScreenData(index);
            g_frontendResourceScreenFlags[index] |= 1;
        }
        w->words[2] = data + offset;
    }
}

/**
 * Slips a wrapper widget between a widget and its parent.
 * @behavior Gives added the node's parent, next sibling and place in the sibling list, and makes node its only
 *     child. Clears the node's next link and its x and y position.
 * @param node widget that becomes the child; it MUST have a parent.
 * @param added wrapper widget; its parent, next and child links are overwritten.
 * @hazard When node is not the first child and the id search finds no predecessor, a null pointer is written
 *     through.
 */
void Node_WrapNodeInParent(struct Tree *node, struct Tree *added) {
    struct Tree *parent;

    added->child = node;
    added->parent = node->parent;
    added->next = node->next;
    parent = node->parent;
    if (parent->child == node) {
        parent->child = added;
    } else {
        findPredecessor(parent, (u16)node->id)->next = added;
    }
    node->next = 0;
    node->parent = added;
    node->x = 0;
    node->y = 0;
}

/**
 * Repoints the data references held by widgets from one object to another across a widget tree.
 * @behavior Recurses over siblings and children. In widgets flagged 0x10 it rewrites any of the four words at
 *     offsets 0x2C to 0x38 equal to from, and in widgets of kind 2 it rewrites the pointer at 0x44. Parent,
 *     sibling and child links are not touched.
 * @param node first widget to scan; MAY be null.
 * @param from address to replace.
 * @param to address written in its place.
 */
void Node_ReplaceNodeRefs(MenuWidget *node, void *from, void *to) {
    if (node != 0) {
        if (node->sibling != 0) {
            Node_ReplaceNodeRefs(node->sibling, from, to);
        }
        if (node->child != 0) {
            Node_ReplaceNodeRefs(node->child, from, to);
        }
        if (node->flags & 0x10) {
            if (node->next == from) {
                node->next = to;
            }
            if ((void *)node->thirdLink == from) {
                node->thirdLink = (s32)to;
            }
            if (node->text == from) {
                node->text = to;
            }
            if ((void *)node->value == from) {
                node->value = (s32)to;
            }
        }
        if (node->kind == 2) {
            if (node->cells == from) {
                node->cells = to;
            }
        }
    }
}

/* Swaps two widgets within the widget tree: after walking up from the first widget to the root
   (type 2), it finds each widget's predecessor in its parent's child list, links the other widget
   in its place (as the predecessor's next or the parent's first child), and swaps the two widgets'
   parent and next links. */
/**
 * Exchanges the positions of two widgets in the widget tree.
 * @behavior Relinks each widget's predecessor or parent to the other widget, then swaps the two parent and next
 *     sibling links. Children and screen positions stay with their widget.
 * @param a first widget; it MUST have a parent.
 * @param b second widget; it MUST have a parent.
 * @hazard Before swapping, it walks up from a until it meets a widget of type 2. A tree without one dereferences a
 *     null parent.
 */
void Node_SwapWidgetTreePositions(WidgetTreeNode *a, WidgetTreeNode *b) {
    WidgetTreeNode *w;
    WidgetTreeNode *cursorA;
    WidgetTreeNode *cursorB;
    WidgetTreeNode saved;

    cursorA = a;
root:
    if (cursorA->type != 2) {
        cursorA = cursorA->parent;
        goto root;
    }
    cursorA = a->parent;
    w = cursorA->child;
    cursorA = 0;
    goto testA;
nextA:
    w = cursorA->next;
testA:
    if (w != a) {
        cursorA = w;
        if (cursorA != 0) {
            goto nextA;
        }
    }
    cursorB = b->parent;
    w = cursorB->child;
    cursorB = 0;
    goto testB;
nextB:
    w = cursorB->next;
testB:
    if (w != b) {
        cursorB = w;
        if (cursorB != 0) {
            goto nextB;
        }
    }
    if (cursorA != 0) {
        cursorA->next = b;
    } else {
        a->parent->child = b;
    }
    if (cursorB != 0) {
        cursorB->next = a;
    } else {
        b->parent->child = a;
    }
    saved = *a;
    a->next = b->next;
    a->parent = b->parent;
    b->next = saved.next;
    b->parent = saved.parent;
}

/**
 * Computes the pixel width of the leading characters of a string as drawn in a font.
 * @behavior Sums the glyph widths of the first length characters and adds the font's letter spacing times length
 *     minus 1. Changes nothing.
 * @param font font index in the open archive.
 * @param text string to measure; its first length bytes MUST be 32 or above.
 * @param length number of characters to measure; SHOULD be at least 1.
 * @return width in pixels.
 * @note A length of 0 or less yields the letter spacing times length minus 1, not 0.
 */
s32 Node_MeasureTextPrefix(s32 font, u8 *text, s32 length) {
    GlyphBuffer *record;
    s32 i;
    s32 total;

    record = Node_GetGlyphBuffer(font);
    total = 0;
    for (i = 0; i < length; i++) {
        total += record->glyphs[*text++ - 32].width;
    }
    total += Node_GetFontLetterSpacing(font) * (length - 1);
    return total;
}

/**
 * Writes the two adjacent option bytes at offset 0x2C of a record.
 * @behavior Stores first at offset 0x2C and second at offset 0x2D.
 * @param record record to change.
 * @param first byte stored at offset 0x2C.
 * @param second byte stored at offset 0x2D.
 */
void Node_SetRecordBytePair(struct Pair2C *record, u8 first, u8 second) {
    ((TextWidget *)record)->font = first;
    ((TextWidget *)record)->style = second;
}

/**
 * Writes the data word at offset 0x2C of a widget, which is the image number on an image widget.
 * @behavior Stores value in the widget. No texture is loaded or released.
 * @param object widget to change.
 * @param value word to store.
 */
void Node_SetArchiveHandle(void *object, int value) {
    struct MenuWidget *widget = object;
    widget->value = value;
}

/**
 * Second entry point with the same effect as Node_SetArchiveHandle.
 * @behavior Stores value in the word at offset 0x2C of the widget. No texture is loaded or released.
 * @param object widget to change.
 * @param value word to store.
 */
void Node_AssignArchiveHandle(void *object, int value) {
    struct MenuWidget *widget = object;
    widget->value = value;
}

/**
 * Writes all four data words of a widget at once.
 * @behavior Stores the values in the widget's words 0 to 3, starting at offset 0x2C.
 * @param record widget to change.
 * @param first value for word 0.
 * @param second value for word 1.
 * @param third value for word 2.
 * @param fourth value for word 3.
 */
void Node_SetRecordValueQuad(struct UiWidget *record, s32 first, s32 second, s32 third, s32 fourth) {
    record->words[0] = first;
    record->words[1] = second;
    record->words[2] = third;
    record->words[3] = fourth;
}

/* Draws a widget's variant image: when Widget_ComputeWidgetBounds accepts the widget at the position, picks the
   pressed (flag 0x100), highlighted (flag 0x40) or normal image of the widget, and when present
   moves the position back by the image's offset scaled by the style's scale factors and draws it
   through Widget_DrawWidget with the same flags and style. */
/**
 * Renders the image of a button that matches its interaction state.
 * @behavior Picks the pressed image when draw flag 0x100 is set, else the highlighted image for flag 0x40, else
 *     the normal one. Draws it shifted back by the image's own offset times the draw scale. Draws nothing when the
 *     widget bounds are rejected or that image is null.
 * @param widget button widget with its normal, selected and disabled images.
 * @param args draw context passed by value: position, scale and state flags.
 */
void Node_DrawButtonImage(DraftWidget *widget, sm_dldc args) {
    Shared_Quad box0;
    Shared_Quad box1;
    struct MenuWidget *image;

    if (Widget_ComputeWidgetBounds((struct WidgetRect *)&box0, (struct WidgetRect *)&box1, (WidgetLayout *)widget, &args) != 0) {
        if (args.flags & 0x100) {
            image = widget->disabled;
        } else if (args.flags & 0x40) {
            image = widget->selected;
        } else {
            image = widget->normal;
        }
        if (image != 0) {
            args.x -= (s32)(image->x * args.XScale);
            args.y -= (s32)(image->y * args.YScale);
            Widget_DrawWidget((struct DraftWidget *)image, args);
        }
    }
}

/* Draws the first child of a window with the arguments passed by value after clearing g_frontendRenderStateInitialized once Widget_ComputeWidgetBounds resolves the window's rectangle, and when flag 0x200 of the halfword at 0x12 is set it saves the four values N64Eng_GetClipBounds reports, narrows them by the resolved basis through Node_ClampRectToClip_FrontendOpenresourcearchive, giving up when it fails, and installs them through N64Eng_SetClipBounds around the draw, restoring the saved values after it. */
/**
 * Renders the children of a window widget, confining them to the window when its flag 0x200 is set.
 * @behavior Clears the frontend render state initialized flag. When the window bounds are accepted, draws the
 *     visible child list. With flag 0x200 it narrows the global clip rectangle to the window for the draw and
 *     restores it afterwards.
 * @param widget window widget.
 * @param args draw context passed by value and handed on to the children.
 * @note Nothing is drawn when the window and the current clip rectangle do not overlap.
 */
void Node_DrawClippedChildren(WidgetLayout *widget, sm_dldc args) {
    struct WidgetRect basis;
    struct WidgetRect value;
    struct WidgetRect transformed;
    struct WidgetRect first;
    s32 changed;
    UiWidget *window = widget;

    changed = 0;
    g_frontendRenderStateInitialized = 0;
    if (Widget_ComputeWidgetBounds((struct WidgetRect *)&first, (struct WidgetRect *)&basis, widget, &args) != 0) {
        if ((window->flags & 0x200) != 0) {
            N64Eng_GetClipBounds(&value.left, &value.top, &value.right, &value.bottom);
            transformed = value;
            if (Node_ClampRectToClip(&transformed, &basis) == 0) {
                return;
            }
            N64Eng_SetClipBounds(transformed.left, transformed.top,
                          transformed.right, transformed.bottom);
            changed = 1;
        }
        Widget_DrawVisibleSiblings((Widget *)window->children, args);
        if (changed != 0) {
            N64Eng_SetClipBounds(value.left, value.top, value.right, value.bottom);
        }
    }
}

/**
 * Intersects a rectangle with a clip rectangle in place.
 * @behavior Narrows each edge of rect to clip. When the overlap is empty on an axis, forces that axis to span one
 *     unit.
 * @param[in,out] rect rectangle to narrow.
 * @param[in] clip rectangle to stay within.
 * @return 1 when the two overlap, 0 when either axis had to be forced.
 */
s32 Node_ClampRectToClip(struct WidgetRect *rect, struct WidgetRect *clip) {
    s32 ok;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 v;

    x0 = rect->left;
    ok = 1;
    if (x0 < clip->left) {
        x0 = clip->left;
    }
    x1 = rect->right;
    rect->left = x0;
    if (clip->right < x1) {
        x1 = clip->right;
    }
    y0 = rect->top;
    rect->right = x1;
    if (y0 < clip->top) {
        y0 = clip->top;
    }
    y1 = rect->bottom;
    rect->top = y0;
    if (clip->bottom < y1) {
        y1 = clip->bottom;
    }
    rect->bottom = y1;
    v = rect->left + 1;
    if (rect->right < v) {
        rect->right = v;
        ok = 0;
    }
    v = rect->top + 1;
    if (rect->bottom < v) {
        rect->bottom = v;
        ok = 0;
    }
    return ok;
}

/* Records the last column and row of a width by height area: stores width - 1 and height - 1 in
   g_frontendViewportWidth and g_frontendViewportHeight, and fills the rectangle g_frontendClipBounds with zero to width - 1 and zero
   to height - 1. */
/**
 * Establishes the drawable area for a screen of the given size.
 * @behavior Stores width - 1 and height - 1 as the frontend viewport limits and sets the frontend clip rectangle
 *     from (0, 0) to those limits.
 * @param width screen width in pixels.
 * @param height screen height in pixels.
 */
void Node_SetDisplayClipBounds(s32 width, s32 height) {
    struct WidgetRect *rect = &g_frontendClipBounds;

    width--;
    height--;
    g_frontendViewportWidth = width;
    g_frontendViewportHeight = height;
    rect->top = 0;
    rect->left = 0;
    rect->right = width;
    rect->bottom = height;
}

/**
 * Empty hook that the screen manager calls during teardown.
 * @behavior Returns at once and changes nothing.
 */
void Node_NoOperation(void) {
}

/* Orders two records by their unsigned halfword value, returning the difference in the
   shape a sort comparator uses. */
/**
 * Sort comparator that orders glyph keys by their unsigned halfword at offset 0x14.
 * @behavior Changes nothing.
 * @param a first record.
 * @param b second record.
 * @return the first value minus the second: negative, zero or positive.
 */
int Node_CompareRecordShortValues(struct TextSprite *a, struct TextSprite *b) {
    return a->glyph - b->glyph;
}

/* Releases every loaded slot of the active, referenced entries of the pool at g_frontendResourceFontCount: each
   loaded slot (flag 1) has its data released through Image_ReleaseImage, its flags and owner cleared and
   the entry's reference count decremented, and an entry left without references is unloaded
   through Node_ReleaseChunkImages and marked inactive. Pool layout and indexed slot access follow Node_ReleaseChunkImages. */
/**
 * Evicts the cached glyph images of every font that is currently in use.
 * @behavior For each active font with a nonzero use count, releases every loaded glyph image, clears its flags and
 *     timer and lowers the use count. A font whose count reaches 0 has its bitmap buffer freed and is marked
 *     inactive, so it reloads on next use.
 */
void Node_ReleaseActiveChunkImages(void) {
    s32 e;
    s32 n;
    s32 i;
    t_char *slot;

    for (e = 0; e < g_frontendResourceFontCount.count; e++) {
        if (g_frontendResourceFontCount.entries[e].NumInUse != 0 && g_frontendResourceFontCount.entries[e].Active != 0) {
            for (n = 0; n < g_frontendResourceFontCount.entries[e].TableEntry->bitmapCount; n++) {
                slot = g_frontendResourceFontCount.entries[e].Char[n];
                for (i = 0; i < 96; i++) {
                    if (slot[i].SMFlags & 1) {
                        Image_ReleaseImage(&slot[i].Vram);
                        slot[i].SMFlags = 0;
                        slot[i].CharTimer = 0;
                        g_frontendResourceFontCount.entries[e].NumInUse--;
                    }
                }
            }
            if (g_frontendResourceFontCount.entries[e].NumInUse == 0) {
                Node_ReleaseChunkImages(e);
                g_frontendResourceFontCount.entries[e].Active = 0;
            }
        }
    }
}

/**
 * Rebases every address in a freshly loaded screen so that it points into its current memory block.
 * @behavior Walks siblings and children, adding base - old to the parent, child, next and data pointers. Clears
 *     out of range image numbers, sets flag 0x800 on type 2 widgets, zeroes word 3 of type 4 widgets and resolves
 *     the packed references of type 8 widgets, which MAY load further screens.
 * @param widget first widget of the list; MAY be null.
 * @param base address the screen data now sits at.
 * @param old value the stored addresses are relative to.
 * @note A type 2 widget with neither siblings nor children has its parent word cleared instead of rebased.
 */
void Node_RelocateWidgetTree(UiWidget *widget, s32 base, s32 old) {
    for (; widget != 0; widget = widget->next) {
        if (widget->flags & 0x10) {
            if (widget->words[0] != 0) {
                widget->words[0] = widget->words[0] + base - old;
            }
            if (widget->words[1] != 0) {
                widget->words[1] = widget->words[1] + base - old;
            }
            if (widget->words[2] != 0) {
                widget->words[2] = widget->words[2] + base - old;
            }
            if (widget->words[3] != 0) {
                widget->words[3] = widget->words[3] + base - old;
            }
        }
        switch (widget->type) {
            case 3:
                if (widget->words[0] < 0 || g_frontendResourceTextureCount.count - 1 < widget->words[0]) {
                    widget->words[0] = 0;
                }
                break;
            case 2:
                if (widget->extra != 0) {
                    widget->extra = widget->extra + base - old;
                }
                widget->flags |= 0x800;
                break;
            case 4:
                widget->words[3] = 0;
                break;
            case 8:
                Node_ResolveWidgetResourceReference(widget);
                break;
        }
        if ((widget->name != 0 && (widget->next != 0 || widget->children != 0)) || widget->type != 2) {
            widget->name = widget->name + base - old;
        } else {
            widget->name = 0;
        }
        if (widget->children != 0) {
            widget->children = (UiWidget *)((s32)widget->children + base - old);
            Node_RelocateWidgetTree(widget->children, base, old);
        }
        if (widget->next != 0) {
            widget->next = (UiWidget *)((s32)widget->next + base - old);
        }
    }
}

struct Record *Cache_AllocateMemory(s32 size);
u8 *XPlus_CopyString(u8 *dst, u8 *src);
void Node_LoadLanguageStrings(s32 index);
void Cache_FreeMemory(void *allocation);

/* Loads the string table of resource archive section index: frees the previous string buffer and
 * pointer table, reads the section's bytes from the archive file into a fresh buffer (its size is the
 * distance to the next section's start, or to the archive end for the last one), then builds the table of
 * string starts: entry 0 is the buffer, and every byte after a terminating zero starts the next string. */
/**
 * Replaces the in memory string table with that of one language from the open archive.
 * @behavior Frees the previous string buffer and pointer table, reads the language's section into a new buffer and
 *     builds a pointer to the start of each zero terminated string.
 * @param languageIndex language number, from 0 up to the archive's language count minus 1; not range checked.
 * @hazard Reads through the stream handle in the resource state and neither opens nor closes it, so the caller's
 *     archive stream MUST be valid.
 * @note Strings previously returned by Node_GetStringByIndex become invalid.
 */
void Node_LoadLanguageStrings(s32 languageIndex) {
    s32 stringCount;
    s32 bufferSize;
    s32 stringIndex;
    s32 closeArchive;
    u8 *character;

    closeArchive = 0;
    stringCount = g_frontendResourceState.LangTable[languageIndex].count;
    if (g_frontendResourceState.StringBuffer != 0) {
        Cache_FreeMemory(g_frontendResourceState.StringBuffer);
    }
    g_frontendResourceState.StringBuffer = 0;
    if (g_frontendResourceState.StringTable != 0) {
        Cache_FreeMemory(g_frontendResourceState.StringTable);
    }
    g_frontendResourceState.StringTable = 0;
    if (languageIndex < g_frontendResourceState.NLanguages - 1) {
        bufferSize = g_frontendResourceState.LangTable[languageIndex + 1].start - g_frontendResourceState.LangTable[languageIndex].start;
    } else {
        bufferSize = g_frontendResourceState.Header.StringTableLen - g_frontendResourceState.LangTable[languageIndex].start;
    }
    g_frontendResourceState.StringBuffer = Cache_AllocateMemory(bufferSize);
    XStdio_SeekStream(g_frontendResourceState.In, g_frontendResourceState.LangTable[languageIndex].start + g_frontendResourceState.Header.StringTable, 0);
    XStdio_ReadStream(g_frontendResourceState.StringBuffer, bufferSize, 1, g_frontendResourceState.In);
    if (closeArchive) {
        XStdio_CloseStream(g_frontendResourceState.In);
        g_frontendResourceState.In = 0;
    }
    g_frontendResourceState.StringTable = Cache_AllocateMemory(stringCount << 2);
    g_frontendResourceState.StringTable[0] = g_frontendResourceState.StringBuffer;
    stringIndex = 1;
    for (character = (u8 *)&g_frontendResourceState.StringBuffer[1]; character < (u8 *)&g_frontendResourceState.StringBuffer[bufferSize] && stringIndex < stringCount; character++) {
        if (*character == 0) {
            g_frontendResourceState.StringTable[stringIndex] = (char *)(character + 1);
            stringIndex++;
        }
    }
}

/* Opens the menu archive NAME: reads its table of contents, then its image table (with a fresh image
   and load state per entry), its text index (loading section 0), its resource map (with copies when
   g_frontendArchiveResident is set) and its fonts with their bitmap pages and glyph rows; records the name and closes
   the file. */
/**
 * Mounts the frontend resource archive and builds the tables through which its textures, strings, screens and
 * fonts are reached.
 * @behavior Reads the header, allocates the texture, language, screen and font tables, loads the strings of
 *     language 0 and each font's glyph metrics and palettes, records the archive name and closes the file. Screen
 *     data and textures are loaded later on demand.
 * @param name archive file name, a zero terminated string that is copied into the resource state.
 * @note The pristine screen copies used by resident mode are only allocated when that mode is already on.
 */
void Node_OpenResourceArchive(u8 *name) {
    t_resource *res;
    s32 handle;
    _sm_texture_element *texture;
    ArchiveFontRecord *entry;
    _sm_font *font;
    s32 *clutOffsets;
    s32 stride;
    s32 clut;
    s32 i;
    s32 n;
    s32 j;

    res = &g_frontendResourceState;
    handle = XStdio_OpenStream(name, &s_frontendResourceOpenMode);
    res->In = handle;
    XStdio_ReadStream(&g_frontendResourceState.Header, sizeof(t_res_header), 1, handle);
    g_frontendResourceState.NTextures = g_frontendResourceState.Header.TextureTableLen / sizeof(_sm_texture_element);
    if (g_frontendResourceState.NTextures > 0) {
        g_frontendResourceState.VramPool = Cache_AllocateMemory(g_frontendResourceState.NTextures * sizeof(struct OwnedImage));
        g_frontendResourceState.TexTimer = Cache_AllocateMemory(g_frontendResourceState.NTextures * sizeof(struct FrontendTextureTimerEntry));
        g_frontendResourceState.ChromaKey = Cache_AllocateMemory(g_frontendResourceState.NTextures * sizeof(void *));
        texture = g_frontendResourceState.Texture = Cache_AllocateMemory(g_frontendResourceState.Header.TextureTableLen);
        XStdio_SeekStream(res->In, g_frontendResourceState.Header.TextureTable, 0);
        XStdio_ReadStream(texture, sizeof(_sm_texture_element), g_frontendResourceState.NTextures, res->In);
        for (i = 0; i < g_frontendResourceState.NTextures; i++, texture++) {
            texture->SMFlags = 0;
            texture->TPage = 0;
            g_frontendResourceState.TexTimer[i].retained = 0;
            g_frontendResourceState.TexTimer[i].id = 0;
            g_frontendResourceState.Texture[i].VramAddr = &g_frontendResourceState.VramPool[i];
            Image_ResetImage(&g_frontendResourceState.VramPool[i]);
        }
    }
    g_frontendResourceState.NLanguages = g_frontendResourceState.Header.LanguageTableLen / sizeof(ArchiveTextIndexEntry);
    if (g_frontendResourceState.NLanguages > 0) {
        g_frontendResourceState.LangTable = Cache_AllocateMemory(g_frontendResourceState.Header.LanguageTableLen);
        XStdio_SeekStream(res->In, g_frontendResourceState.Header.LanguageTable, 0);
        XStdio_ReadStream(g_frontendResourceState.LangTable, g_frontendResourceState.Header.LanguageTableLen, 1, res->In);
        Node_LoadLanguageStrings(0);
    }
    g_frontendResourceState.NScreens = g_frontendResourceState.Header.ScreenTableLen / sizeof(ArchiveMapEntry);
    if (g_frontendResourceState.NScreens > 0) {
        g_frontendResourceState.Screen = Cache_AllocateMemory(g_frontendResourceState.Header.ScreenTableLen);
        if (g_frontendArchiveResident != 0) {
            g_frontendResourceState.ScreenOriginal = Cache_AllocateMemory(g_frontendResourceState.Header.ScreenTableLen);
            XPlus_FillBytes(g_frontendResourceState.ScreenOriginal, 0, g_frontendResourceState.Header.ScreenTableLen);
        }
        XStdio_SeekStream(res->In, g_frontendResourceState.Header.ScreenTable, 0);
        XStdio_ReadStream(g_frontendResourceState.Screen, g_frontendResourceState.Header.ScreenTableLen, 1, res->In);
        for (i = 0; i < g_frontendResourceState.NScreens; i++) {
            g_frontendResourceState.Screen[i].data = 0;
        }
        g_frontendResourceState.RefCount = Cache_AllocateMemory(g_frontendResourceState.NScreens * sizeof(s16));
        XPlus_FillBytes(g_frontendResourceState.RefCount, 0, g_frontendResourceState.NScreens * sizeof(s16));
        g_frontendResourceState.ScreenFlags = Cache_AllocateMemory(g_frontendResourceState.NScreens * sizeof(s16));
        XPlus_FillBytes(g_frontendResourceState.ScreenFlags, 0, g_frontendResourceState.NScreens * sizeof(s16));
    }
    if (g_frontendResourceState.Header.FontTableLen > 0) {
        clutOffsets = Cache_AllocateMemory(g_frontendResourceState.Header.FontClutTableLen);
        XStdio_SeekStream(res->In, g_frontendResourceState.Header.FontClutTable, 0);
        XStdio_ReadStream(clutOffsets, g_frontendResourceState.Header.FontClutTableLen, 1, res->In);
        g_frontendResourceState.FontTable = Cache_AllocateMemory(g_frontendResourceState.Header.FontTableLen);
        XStdio_SeekStream(res->In, g_frontendResourceState.Header.FontTable, 0);
        XStdio_ReadStream(g_frontendResourceState.FontTable, g_frontendResourceState.Header.FontTableLen, 1, res->In);
        g_frontendResourceState.NFonts = g_frontendResourceState.Header.FontTableLen / sizeof(ArchiveFontRecord);
        g_frontendResourceState.Font = Cache_AllocateMemory(g_frontendResourceState.NFonts * sizeof(_sm_font));
        XPlus_FillBytes(g_frontendResourceState.Font, 0, g_frontendResourceState.NFonts * sizeof(_sm_font));
        for (i = 0; i < g_frontendResourceState.NFonts; i++) {
            g_frontendResourceState.Font[i].TableEntry = &g_frontendResourceState.FontTable[i];
        }
        clut = 0;
        for (n = 0; n < g_frontendResourceState.NFonts; n++) {
            entry = g_frontendResourceState.Font[n].TableEntry;
            font = &g_frontendResourceState.Font[n];
            XStdio_SeekStream(res->In, g_frontendResourceState.Header.FontData + entry->glyphTableOffset, 0);
            XStdio_ReadStream(font->CharInfo, 8, 96, res->In);
            font->Char = Cache_AllocateMemory(entry->bitmapCount * sizeof(t_char *));
            font->Char[0] = Cache_AllocateMemory(entry->bitmapCount * 96 * sizeof(t_char));
            XPlus_FillBytes(font->Char[0], 0, entry->bitmapCount * 96 * sizeof(t_char));
            for (j = 0; j < entry->bitmapCount; j++) {
                font->Char[j] = font->Char[0] + j * 96;
            }
            if (entry->bitmapCount > 0) {
                stride = (entry->glyphWidth * 2 + 7) & ~7;
                font->Clut = Cache_AllocateMemory(entry->bitmapCount * sizeof(t_char *));
                font->Clut[0] = Cache_AllocateMemory(entry->bitmapCount * stride);
                XStdio_SeekStream(res->In, g_frontendResourceState.Header.CharData + clutOffsets[clut], 0);
                XStdio_ReadStream(font->Clut[0], entry->bitmapCount * stride, 1, res->In);
                for (j = 0; j < entry->bitmapCount; j++) {
                    font->Clut[j] = font->Clut[0] + j * stride;
                }
                if (n < 0) {
                    stride = 0;
                }
                clut += entry->bitmapCount;
            }
        }
        Cache_FreeMemory(clutOffsets);
    } else {
        g_frontendResourceState.NFonts = 0;
    }
    g_frontendResourceState.Init = 1;
    XPlus_CopyString(g_frontendResourceState.Name, name);
    g_frontendResourceState.NeverFreeResources = 0;
    XStdio_CloseStream(g_frontendResourceState.In);
    g_frontendResourceState.In = 0;
}

/* unit NODE_GETIMAGETEXTURE.CPP */
/* Tears down the UI resource set: releases eligible entries, closes active
   subsystems, frees each nested chunk allocation and the shared tables, then
   clears the complete state record. */

/* Expires cached UI resources against the current tick from N64Eng_GetFrameCounter unless the cache is
   locked: releases through Node_ReleaseRetainedImageSlot the first flagged entry whose unretained resource has an
   id below the tick and stops; otherwise, for each live chunk, clears every flagged slot whose time
   has passed (freeing its data through Image_ReleaseImage) and stops as soon as a chunk still holds live
   slots after one expires, freeing through Node_ReleaseChunkImages and clearing each chunk left empty. */

/* Returns a texture's resource id, first loading its pixel and 16-bit palette data, detecting a transparent palette entry and creating the texture resource when it is not yet loaded, and in both cases updates the texture's usage record for the requested mode (1 stamps the next expiry time, 2 pins it, 3 counts a reference); the opened file handle is stored through the header symbol as in the paletted texture loader, and the resource id is held in two locals (the second passed to Smp_CopyAndSwizzleImage), which reproduces the cartridge's three stack slots. */
/**
 * Records one use of a cached texture so that eviction knows how long to keep it.
 * @behavior Mode 1 sets the expiry to the current frame plus 10 unless pinned, mode 2 pins it with an expiry of -1
 *     and mode 3 adds one hold. Other modes change nothing.
 * @param index texture number in the archive.
 * @param mode 1, 2 or 3.
 */
static inline void Frontend_TouchTextureEntry(s32 index, s32 mode) {
    switch (mode) {
        case 1:
            if (g_frontendResourceTextureTimers[index].id != -1) {
                g_frontendResourceTextureTimers[index].id = N64Eng_GetFrameCounter() + 10;
            }
            break;
        case 2:
            g_frontendResourceTextureTimers[index].id = -1;
            break;
        case 3:
            g_frontendResourceTextureTimers[index].retained++;
            break;
    }
}

/* Loads texture and palette data, detects transparency and creates the requested texture resource, storing the opened file handle through the header symbol (a codegen choice that keeps the handle address separate from the header base). */
/**
 * Unmounts the frontend resource archive and frees everything that was loaded from it.
 * @behavior Releases textures, glyph images and screen buffers, closes the stream if open, frees every table and
 *     zeroes the whole resource state.
 * @note Pointers to strings, screens, fonts and textures of the archive MUST NOT be used afterwards.
 */
void Node_CloseResourceArchive(void) {
    s32 i;
    s32 invalid;
    s32 i_chunks;
    s32 offset_chunks;
    s32 offset;
    struct FrontendTextureTimerEntry *resource;
    struct _sm_font *chunk;
    void **block;
    void **tables;
    void **first;
    void **second;
    t_resource *state;
    i = 0;
    if (g_frontendResourceTextureCount.count > 0) {
        invalid = -1;
        offset = 0;
        do {
            if (((ArchiveTextureEntry *)(offset + (s32)g_frontendResourceTextures))->flags & 1) {
                resource = g_frontendResourceTextureTimers + i;
                if (resource->id != invalid && resource->retained == 0) {
                    Node_ReleaseRetainedImageSlot(i);
                }
            }
            offset += 28;
        } while (++i < g_frontendResourceTextureCount.count);
    }
    Node_ReleaseActiveChunkImages();
    state = &g_frontendResourceState;
    if (state->In) XStdio_CloseStream(state->In);
    Node_ReleaseUnprotectedBuffers(1);
    Node_UpdateImageReleaseTimers(1);
    if (state->Texture) Cache_FreeMemory(state->Texture);
    i_chunks = 0;
    Node_ReleaseAllChunkImages();
    offset_chunks = 0;
    if (state->NFonts > 0) {
        do {
            block = (void **)((struct _sm_font *)(offset_chunks + (s32)g_frontendResourceState.Font))->Clut;
            if (block) {
                Cache_FreeMemory(*block);
                Cache_FreeMemory(((struct _sm_font *)(offset_chunks + (s32)g_frontendResourceState.Font))->Clut);
            }
            i_chunks++;
            Cache_FreeMemory(*((struct _sm_font *)(offset_chunks + (s32)g_frontendResourceState.Font))->Char);
            block = (void **)((struct _sm_font *)(offset_chunks + (s32)g_frontendResourceState.Font))->Char;
            offset_chunks += 1180;
            Cache_FreeMemory(block);
        } while (i_chunks < g_frontendResourceState.NFonts);
    }
    tables = g_frontendResourceImagePool;
    if (tables[0]) Cache_FreeMemory(tables[0]);
    first = tables + 3;
    if (tables[3]) Cache_FreeMemory(tables[3]);
    second = tables + 2;
    if (tables[2]) Cache_FreeMemory(tables[2]);
    if (tables[13]) Cache_FreeMemory(tables[13]);
    if (tables[-1]) Cache_FreeMemory(tables[-1]);
    if (tables[10]) Cache_FreeMemory(tables[10]);
    if (tables[11]) Cache_FreeMemory(tables[11]);
    if (tables[-2]) Cache_FreeMemory(tables[-2]);
    if (tables[12]) Cache_FreeMemory(tables[12]);
    if (tables[7]) Cache_FreeMemory(tables[7]);
    if (first[5]) Cache_FreeMemory(first[5]);
    if (second[3]) Cache_FreeMemory(second[3]);
    XPlus_FillBytes((char *)tables - ((char *)&((t_resource *)0)->VramPool - (char *)0), 0, 680);
}

/**
 * Per frame housekeeping that reclaims cached textures and glyph images whose time has run out.
 * @behavior Releases the first loaded, unheld, unpinned texture that has expired and returns. With none, releases
 *     expired glyph images of active fonts, returning after one while that font still has others in use; an
 *     emptied font is unloaded. Does nothing while resources are set never to free.
 */
void Node_EvictExpiredImages(void) {
    s32 now;
    s32 i;
    s32 j;
    s32 k;
    t_char *slot;
    t_char *slots;
    struct FrontendTextureTimerEntry *resource;

    now = N64Eng_GetFrameCounter();
    if (g_frontendResourceState.NeverFreeResources != 0) {
        return;
    }
    for (i = 0; i < g_frontendResourceState.NTextures; i++) {
        if (g_frontendResourceState.Texture[i].SMFlags & 1) {
            resource = &g_frontendResourceState.TexTimer[i];
            if (resource->id != -1 && resource->retained == 0 && resource->id < now) {
                Node_ReleaseRetainedImageSlot(i);
                return;
            }
        }
    }
    for (i = 0; i < g_frontendResourceState.NFonts; i++) {
        if (g_frontendResourceState.Font[i].NumInUse != 0 && g_frontendResourceState.Font[i].Active != 0) {
            for (j = 0; j < g_frontendResourceState.Font[i].TableEntry->bitmapCount; j++) {
                slots = g_frontendResourceState.Font[i].Char[j];
                for (k = 0; k < 96; k++) {
                    slot = &slots[k];
                    if ((slot->SMFlags & 1) && slot->CharTimer < now) {
                        Image_ReleaseImage(&slot->Vram);
                        slot->CharTimer = 0;
                        slot->SMFlags &= ~1;
                        g_frontendResourceState.Font[i].NumInUse--;
                        if (g_frontendResourceState.Font[i].NumInUse != 0) {
                            return;
                        }
                    }
                }
            }
            if (g_frontendResourceState.Font[i].NumInUse == 0) {
                Node_ReleaseChunkImages(i);
                g_frontendResourceState.Font[i].Active = 0;
            }
        }
    }
}

/**
 * Provides the video memory image of an archive texture, loading it from the archive on first use.
 * @behavior A loaded texture is only touched. Otherwise opens the archive, reads pixels and palette, records the
 *     chroma key, builds the image, marks the texture loaded and closes the file. Both paths apply the retention
 *     mode.
 * @param index texture number in the archive; not range checked.
 * @param mode 1 keeps it ten more frames, 2 pins it, 3 adds a hold that MUST be released with
 *     Node_ReleaseRetainedImageSlot.
 * @return address of the texture's owned image.
 * @note Row stride is derived only for 4, 8 and 16 bit textures; for other depths the computed pixel size is 0.
 */
s32 Node_GetImageTexture(s32 index, s32 mode) {
    s32 id;
    s32 texture;
    u16 *palette;
    void *pixels;
    s32 paletteBytes;
    s32 stride;
    s32 transparent;
    s32 size;
    s32 i;
    s32 format;
    ArchiveTextureEntry *entry;

    if (g_frontendResourceTextures[index].flags & 1) {
        Frontend_TouchTextureEntry(index, mode);
        return g_frontendResourceTextures[index].imageHandle;
    }
    palette = 0;
    paletteBytes = 0;
    id = g_frontendResourceTextures[index].imageHandle;
    stride = 0;
    N64Eng_GetTimeSeconds();
    ((t_resource *)((char *)&g_frontendResourceFilename - 4))->In = XStdio_OpenStream(&g_frontendResourceFilename, &s_frontendResourceOpenMode);
    entry = &g_frontendResourceFilename.textureEntries[index];
    transparent = 0;
    if (entry->bitsPerPixel == 8) {
        stride = (entry->width + 7) & -8;
    } else if (entry->bitsPerPixel == 4) {
        stride = (entry->width + 15) & -16;
    } else if (entry->bitsPerPixel == 16) {
        stride = (entry->width + 3) & -4;
    }
    Frontend_ClearOwnedImage(id);
    texture = id;
    size = stride * entry->height * entry->bitsPerPixel / 8;
    pixels = Cache_AllocateMemory(size);
    XStdio_SeekStream(g_frontendResourceState.In, g_frontendResourceState.Header.TextureData + entry->pixelOffset, 0);
    XStdio_ReadStream(pixels, size, 1, g_frontendResourceState.In);
    if (entry->paletteCount > 0) {
        paletteBytes = entry->paletteCount * 2;
        palette = Cache_AllocateMemory(paletteBytes);
        XStdio_SeekStream(g_frontendResourceState.In, g_frontendResourceState.Header.TextureData + entry->paletteOffset, 0);
        XStdio_ReadStream(palette, paletteBytes, 1, g_frontendResourceState.In);
        for (i = 0; i < entry->paletteCount; i++) {
            if (!(palette[i] & 1)) {
                transparent = 1;
                g_frontendResourceChromaKeys[index] = palette[i];
                break;
            }
        }
        if (i == entry->paletteCount) {
            transparent = 0;
            g_frontendResourceChromaKeys[index] = 0xFF000000;
        }
    }
    format = -1;
    if (entry->paletteCount > 0) {
        if (entry->bitsPerPixel == 8) {
            format = 32;
            if (transparent) {
                format = 30;
            }
        } else {
            format = 22;
            if (transparent) {
                format = 20;
            }
        }
    } else if (entry->bitsPerPixel == 16) {
        format = 5;
    } else if (entry->bitsPerPixel == 24) {
        format = 8;
    } else if (entry->bitsPerPixel == 32) {
        format = 12;
    }
    Frontend_ConfigureOwnedImage((struct Config *)id, format, entry->width, entry->height, stride, entry->height, 1, size, (int)pixels, 1, paletteBytes,
                  (int)palette, entry->paletteCount);
    Smp_CopyAndSwizzleImage((struct GameImage *)texture, (struct GameImage *)id);
    g_frontendResourceTextures[index].flags |= 1;
    XStdio_CloseStream(g_frontendResourceState.In);
    g_frontendResourceState.In = 0;
    N64Eng_GetTimeSeconds();
    Frontend_TouchTextureEntry(index, mode);
    return g_frontendResourceTextures[index].imageHandle;
}

/**
 * Decodes an archive texture into an image owned by the caller, leaving the texture cache unchanged.
 * @behavior Copies the cached image when the texture is loaded. Otherwise opens the archive, reads pixels and
 *     palette into new buffers that the output owns, records the chroma key and closes the file.
 * @param index texture number in the archive; not range checked.
 * @param output address of the image record to fill; the caller MUST release it.
 * @bug The palette is allocated at two bytes per colour but scanned as 32 bit words, which reads past the end of
 *     the buffer.
 */
void Node_LoadTextureIntoOutput(s32 index, s32 output) {
    s32 *palette;
    s32 *pixels;
    s32 paletteBytes;
    s32 stride;
    s32 transparent;
    s32 size;
    s32 i;
    s32 format;
    ArchiveTextureEntry *entry;

    if (g_frontendResourceTextures[index].flags & 1) {
        Frontend_CopyOwnedImage(output, g_frontendResourceTextures[index].imageHandle);
        return;
    }
    palette = 0;
    paletteBytes = 0;
    stride = 0;
    ((t_resource *)((char *)&g_frontendResourceFilename - 4))->In = XStdio_OpenStream(&g_frontendResourceFilename, &s_frontendResourceOpenMode);
    entry = &g_frontendResourceFilename.textureEntries[index];
    transparent = 0;
    if (entry->bitsPerPixel == 8) {
        stride = (entry->width + 7) & -8;
    } else if (entry->bitsPerPixel == 4) {
        stride = (entry->width + 15) & -16;
    } else if (entry->bitsPerPixel == 16) {
        stride = (entry->width + 3) & -4;
    }
    size = stride * entry->height * entry->bitsPerPixel / 8;
    pixels = Cache_AllocateMemory(size);
    XStdio_SeekStream(g_frontendResourceState.In, g_frontendResourceState.Header.TextureData + entry->pixelOffset, 0);
    XStdio_ReadStream(pixels, size, 1, g_frontendResourceState.In);
    if (entry->paletteCount > 0) {
        paletteBytes = entry->paletteCount * 2;
        palette = Cache_AllocateMemory(paletteBytes);
        XStdio_SeekStream(g_frontendResourceState.In, g_frontendResourceState.Header.TextureData + entry->paletteOffset, 0);
        XStdio_ReadStream(palette, paletteBytes, 1, g_frontendResourceState.In);
        for (i = 0; i < entry->paletteCount; i++) {
            if (!(palette[i] & 0xFF000000)) {
                transparent = 1;
                g_frontendResourceChromaKeys[index] = palette[i];
                break;
            }
        }
        if (i == entry->paletteCount) {
            transparent = 0;
            g_frontendResourceChromaKeys[index] = 0xFF000000;
        }
    }
    format = -1;
    if (entry->paletteCount > 0) {
        if (entry->bitsPerPixel == 8) {
            format = 32;
            if (transparent) {
                format = 30;
            }
        } else {
            format = 22;
            if (transparent) {
                format = 20;
            }
        }
    } else if (entry->bitsPerPixel == 16) {
        format = 28;
    } else if (entry->bitsPerPixel == 24) {
        format = 8;
    } else if (entry->bitsPerPixel == 32) {
        format = 12;
    }
    Frontend_ConfigureOwnedImage(output, format, entry->width, entry->height, stride, entry->height, 1, size, pixels, 1, paletteBytes,
                  palette, entry->paletteCount);
    XStdio_CloseStream(g_frontendResourceState.In);
    g_frontendResourceState.In = 0;
}

/* unit NODE_GETBANKTILETEXTURE.CPP */
/* Advances the deferred-release timers: for each of the g_frontendResourceTextureCount slots (all reset first when mode
   is 1) whose owner is not -1, counts the delay down, and once it has run out releases the slot's
   loaded resource data through Image_ReleaseImage, clearing its loaded flag, and clears the owner. */


/**
 * Drops one hold from every unpinned texture, freeing those that have none left.
 * @behavior For each texture not pinned at -1, lowers a positive hold count by one; at zero, releases its image if
 *     loaded and clears its expiry. Mode 1 first clears all expiries and holds, which frees every loaded texture.
 * @param mode 1 to free everything including pinned textures; any other value for a single countdown step.
 */
void Node_UpdateImageReleaseTimers(s32 mode) {
    s32 i;

    for (i = 0; i < g_frontendResourceTextureCount.count; i++) {
        if (mode == 1) {
            g_frontendResourceTextureCount.timers[i].delay = 0;
            g_frontendResourceTextureCount.timers[i].owner = 0;
        }
        if (g_frontendResourceTextureCount.timers[i].owner != -1) {
            if (g_frontendResourceTextureCount.timers[i].delay > 0) {
                g_frontendResourceTextureCount.timers[i].delay--;
            } else {
                if (g_frontendResourceTextureCount.resources[i].SMFlags & 1) {
                    Image_ReleaseImage(g_frontendResourceTextureCount.resources[i].VramAddr);
                    g_frontendResourceTextureCount.resources[i].SMFlags &= ~1;
                }
                g_frontendResourceTextureCount.timers[i].owner = 0;
            }
        }
    }
}

#include "Frontend/node_layouts.h"

/**
 * Provides the texture of one glyph of a font for a render style, loading it on first use.
 * @behavior A loaded glyph has its expiry moved ten frames ahead. Otherwise reads the font's whole bitmap data on
 *     its first use, builds the texture with the style's palette, marks the glyph loaded and raises the font's use
 *     count.
 * @param which glyph number, 0 to 95.
 * @param group font index in the open archive.
 * @param pass palette and glyph slot set to use, below the font's bitmap count.
 * @return the glyph texture, or null when the glyph has a zero width or height field.
 * @note The first load swizzles oversized glyphs in place in the shared bitmap data.
 */
void *Node_GetBankTileTexture(u8 which, s32 group, s32 pass) {
    s32 sizes[96];
    NodeTexture scratch;
    NodeTexture *texture;
    NodeTexture *into;
    BankImage *image;
    s32 kind;
    Tile *tile;
    TextureSlot *slot;
    s32 threshold;
    NodeBank *bank;
    TextureSlot *slots;
    s32 index;
    s32 code;
    s32 stamp;
    s32 size;
    s32 bytes;
    s32 i;

    slots = ((NodeBank *)g_frontendResourceState.Font)[group].slotsByPass[pass];
    index = which;
    {
    if (slots[index].flags & 1) {
        NodeBank *cachedBank;
        stamp = N64Eng_GetFrameCounter() + 10;
        slots[index].stamp = stamp;
        cachedBank = &((NodeBank *)g_frontendResourceState.Font)[group];
        if (cachedBank->held == 0 && cachedBank->stamp != -1) {
            cachedBank->stamp = stamp;
        }
        return &slots[which].texture;
    }
    }
    kind = 0;
    N64Eng_GetTimeSeconds();
    image = ((NodeBank *)g_frontendResourceState.Font)[group].image;
    tile = &((NodeBank *)g_frontendResourceState.Font)[group].tiles[index];
    slot = &slots[index];
    code = 0;
    if (tile->width == 0 || tile->height == 0) {
        return 0;
    }
    texture = &slot->texture;
    Frontend_ClearOwnedImage(texture);
    into = texture;
    if (image->depth == 0) {
        code = 32;
    } else if (image->depth < 17) {
        code = 4;
    } else if (image->depth < 257) {
        code = 8;
    }
    if (image->depth > 0) {
        kind = 20;
        if (code == 8) {
            kind = 30;
        }
    } else if (code == 16) {
        kind = 28;
    } else if (code == 24) {
        kind = 8;
    } else if (code == 32) {
        kind = 12;
    }
    if (((NodeBank *)g_frontendResourceState.Font)[group].loaded == 0) {
        s32 *tables = &g_frontendResourceState.Header.FontData;

        bank = &((NodeBank *)*(struct _sm_font **)((char *)tables +
            ((char *)&g_frontendResourceState.Font -
             (char *)&g_frontendResourceState.Header.FontData)))[group];
        g_frontendResourceState.In = XStdio_OpenStream(&g_frontendResourceState.Name, &s_frontendResourceOpenMode);
        size = bank->image->size;
        i = 0;
        bank->offsets[0] = Cache_AllocateMemory(size);
        XStdio_SeekStream(g_frontendResourceState.In, g_frontendResourceState.Header.CharData + bank->image->base, 0);
        XStdio_ReadStream(((NodeBank *)g_frontendResourceState.Font)[group].offsets[0], size, 1, g_frontendResourceState.In);
        do {
            sizes[i] = bank->tiles[i].stride * bank->tiles[i].height;
            sizes[i] = sizes[i] * code / 8;
            bank->offsets[i] = bank->offsets[0] + (bank->tiles[i].offset - bank->image->base);
            i += 1;
        } while (i < 96);
        threshold = 0x1000;
        if (image->depth > 0) {
            threshold = 0x800;
        }
        i = 0;
        do {
            if (threshold < sizes[i]) {
                Tile *big = &((NodeBank *)g_frontendResourceState.Font)[group].tiles[i];

                Frontend_ClearOwnedImage(&scratch);
                Frontend_ConfigureOwnedImage((struct Config *)&scratch, kind, big->width, big->height, big->stride, big->height, 0, sizes[i],
                              (int)((NodeBank *)g_frontendResourceState.Font)[group].offsets[i], 0, image->depth * 2,
                              (int)((NodeBank *)g_frontendResourceState.Font)[group].listsByPass[pass], image->depth);
                Image_SwizzleImage(&scratch);
                Frontend_ReleaseOwnedImageBuffers(&scratch);
            }
            i += 1;
        } while (i < 96);
        XStdio_CloseStream(g_frontendResourceState.In);
        g_frontendResourceState.In = 0;
        bank->loaded = 1;
    }
    bytes = tile->stride * tile->height * code >> 3;
    Frontend_ConfigureOwnedImage((struct Config *)texture, kind, tile->width, tile->height, tile->stride, tile->height, 0,
                  bytes, (int)((NodeBank *)g_frontendResourceState.Font)[group].offsets[which], 0,
                  image->depth * 2, (int)((NodeBank *)g_frontendResourceState.Font)[group].listsByPass[pass], image->depth);
    Smp_SetImageStateWord(0);
    Smp_CopyAndSwizzleImage(into, texture);
    Smp_SetImageStateWord(1);
    N64Eng_GetTimeSeconds();
    slot->stamp = N64Eng_GetFrameCounter() + 10;
    ((NodeBank *)g_frontendResourceState.Font)[group].loads += 1;
    slot->flags |= 1;
    return &slot->texture;
}

/* unit NODE_ACQUIREARCHIVEENTRY.CPP */
/* Unloads entry index of the pool at g_frontendResourceFontCount: releases the data of every loaded slot (flag 1) in
   each of the entry's slot ns (the n count comes from the entry's definition) through
   Image_ReleaseImage and clears the flag, frees the entry's buffer through Cache_FreeMemory and clears the
   buffer table when one is held, and marks the entry inactive. */


/**
 * Unloads one font's bitmaps and cached glyph images.
 * @behavior Releases every loaded glyph image in each of the font's slot sets, frees the bitmap buffer, clears the
 *     96 glyph data pointers and marks the font inactive.
 * @param index font index in the open archive.
 * @note The font's in use count is left unchanged.
 */
void Node_ReleaseChunkImages(s32 index) {
    s32 n;
    s32 i;
    t_char *slot;

    for (n = 0; n < g_frontendResourceFontCount.entries[index].TableEntry->bitmapCount; n++) {
        slot = g_frontendResourceFontCount.entries[index].Char[n];
        for (i = 0; i < 96; i++) {
            if (slot[i].SMFlags & 1) {
                Image_ReleaseImage(&slot[i].Vram);
                slot[i].SMFlags &= ~1;
            }
        }
    }
    if (g_frontendResourceFontCount.entries[index].CharBits[0] != 0) {
        Cache_FreeMemory(g_frontendResourceFontCount.entries[index].CharBits[0]);
        g_frontendResourceFontCount.entries[index].CharBits[0] = 0;
        for (n = 0; n < 96; n++) {
            g_frontendResourceFontCount.entries[index].CharBits[n] = 0;
        }
    }
    g_frontendResourceFontCount.entries[index].Active = 0;
}

/* Loads entry index of the menu archive into memory and counts the use: in cache mode 1 an entry
   already loaded is restored from its saved copy and rebased; otherwise an entry not yet loaded is
   read from the archive file into a new buffer (and copied into a second buffer when copies are
   kept) and rebased. */
/**
 * Takes a reference on a screen and ensures its widget data is resident and relocated.
 * @behavior Raises the screen's reference count. In never free mode a resident screen is restored from its
 *     pristine copy and relocated. A screen that is absent is read from the archive, copied when resident mode is
 *     on and relocated.
 * @param index screen number; not range checked. Release with Node_ReleaseReferencedBuffer.
 * @hazard Never free mode restores from the pristine copy, which exists only when resident mode was on.
 */
void Node_AcquireArchiveEntry(s32 index) {
    void *data;
    g_frontendResourceState.RefCount[index]++;
    if (g_frontendResourceState.NeverFreeResources == 1 && g_frontendResourceState.Screen[index].data != 0) {
        XPlus_CopyBytes(g_frontendResourceState.Screen[index].data, g_frontendResourceState.ScreenOriginal[index].data, g_frontendResourceState.Screen[index].size);
        data = g_frontendResourceState.Screen[index].data;
        Node_RelocateWidgetTree(data, data, g_frontendResourceState.Screen[index].offset - g_frontendResourceState.Screen[0].offset);
    }
    if (g_frontendResourceState.Screen[index].data != 0) return;
    N64Eng_GetTimeSeconds();
    g_frontendResourceState.Screen[index].data = Cache_AllocateMemory(g_frontendResourceState.Screen[index].size);
    g_frontendResourceState.In = XStdio_OpenStream(g_frontendResourceState.Name, &s_frontendResourceOpenMode);
    XStdio_SeekStream(g_frontendResourceState.In, g_frontendResourceState.Header.ScreenData + g_frontendResourceState.Screen[index].offset, 0);
    XStdio_ReadStream(g_frontendResourceState.Screen[index].data, g_frontendResourceState.Screen[index].size, 1, g_frontendResourceState.In);
    if (g_frontendArchiveResident != 0) {
        g_frontendResourceState.ScreenOriginal[index].data = Cache_AllocateMemory(g_frontendResourceState.Screen[index].size);
        XPlus_CopyBytes(g_frontendResourceState.ScreenOriginal[index].data, g_frontendResourceState.Screen[index].data, g_frontendResourceState.Screen[index].size);
    }
    XStdio_CloseStream(g_frontendResourceState.In);
    g_frontendResourceState.In = 0;
    data = g_frontendResourceState.Screen[index].data;
    Node_RelocateWidgetTree(data, data, g_frontendResourceState.Screen[index].offset - g_frontendResourceState.Screen[0].offset);
    N64Eng_GetTimeSeconds();
}

/* unit NODE_CONFIGURESCROLLEDTABLECELL.CPP */
/* The records are 1180 bytes apart; the global points into the heap. */

typedef struct List List;

/* Releases the buffers of the pool at g_frontendResourceScreenCount: every entry holding a buffer that is not locked
   (flag 1) unless force is set has its reference count forced to one and dropped, and when it
   reaches zero the buffer is freed through Cache_FreeMemory, along with the entry's secondary buffer
   when secondary buffers are in use (g_frontendArchiveResident), and the entry is cleared. Pool fields read as one struct at g_frontendResourceScreenCount, as in Node_UpdateImageReleaseTimers. */
/**
 * Purges resident screens regardless of how many references they hold.
 * @behavior Frees each resident screen that is not flagged protected, plus its pristine copy in resident mode, and
 *     zeroes its reference count.
 * @param force nonzero purges protected screens too.
 */
void Node_ReleaseUnprotectedBuffers(s32 force) {
    s32 i;

    for (i = 0; i < g_frontendResourceState.NScreens; i++) {
        if (g_frontendResourceState.Screen[i].data != 0 && (!(g_frontendResourceState.ScreenFlags[i] & 1) || force != 0)) {
            g_frontendResourceState.RefCount[i] = 1;
            g_frontendResourceState.RefCount[i]--;
            if (g_frontendResourceState.Screen[i].data != 0 && g_frontendResourceState.RefCount[i] == 0) {
                Cache_FreeMemory(g_frontendResourceState.Screen[i].data);
                if (g_frontendArchiveResident != 0 && g_frontendResourceState.ScreenOriginal != 0 &&
                    g_frontendResourceState.ScreenOriginal[i].data != 0) {
                    Cache_FreeMemory(g_frontendResourceState.ScreenOriginal[i].data);
                }
                g_frontendResourceState.Screen[i].data = 0;
            }
        }
    }
}

/**
 * Empty placeholder in the resource interface.
 * @behavior Returns at once and changes nothing.
 */
void Node_SkipResourceOperation(void) {
}

/**
 * Reports the number of screens in the open archive.
 * @behavior Reads the resource state only.
 * @return screen count.
 */
s16 Node_GetResourceScreenCount(void) {
    return g_frontendResourceState.NScreens;
}

/**
 * Reports the number of textures in the open archive.
 * @behavior Reads the resource state only.
 * @return texture count.
 */
s16 Node_GetResourceTextureCount(void) {
    return g_frontendResourceState.NTextures;
}

/**
 * Reports the number of fonts in the open archive.
 * @behavior Reads the resource state only.
 * @return font count.
 */
s16 Node_GetResourceFontCount(void) {
    return g_frontendResourceState.NFonts;
}

/**
 * Names the screen the archive designates as its entry point.
 * @behavior Reads the archive header only.
 * @return the header's first screen number.
 */
s32 Node_GetFirstResourceScreen(void) {
    return g_frontendResourceState.Header.FirstScreen;
}

/* Returns the width of entry i in the record table g_frontendResourceTextures points
   to; the width and height are read by Node_GetTextureEntryWidth and Node_GetTextureEntryHeight. */
/**
 * Looks up the width of an archive texture without loading it.
 * @behavior Reads the texture table only.
 * @param index texture number; not range checked.
 * @return width in pixels.
 */
s16 Node_GetTextureEntryWidth(s32 index) {
    return g_frontendResourceState.Texture[index].Width;
}

/* Returns the height of entry i in the record table g_frontendResourceTextures points
   to; the width and height are read by Node_GetTextureEntryWidth and Node_GetTextureEntryHeight. */
/**
 * Looks up the height of an archive texture without loading it.
 * @behavior Reads the texture table only.
 * @param index texture number; not range checked.
 * @return height in pixels.
 */
s16 Node_GetTextureEntryHeight(s32 index) {
    return g_frontendResourceState.Texture[index].Height;
}

/**
 * Looks up the transparent colour recorded when a texture was last loaded.
 * @behavior Reads the chroma key table only.
 * @param index texture number; not range checked. The texture SHOULD have been loaded first.
 * @return the first transparent palette value, or 0xFF000000 for a palette without one.
 */
s32 Node_GetTextureChromaKey(s32 index) {
    return g_frontendResourceState.ChromaKey[index];
}

/**
 * Constant stub that always reports success.
 * @behavior Changes nothing.
 * @return always 1.
 */
int Node_ReturnOne(void) {
    return 1;
}

/**
 * Gives up one hold on a cached texture, freeing it when there was no hold left.
 * @behavior A pinned texture is left alone. A positive hold count is only lowered. Otherwise releases the loaded
 *     image and clears the expiry.
 * @param i texture number; not range checked.
 * @note The call that lowers the last hold does not free the image; a later call or eviction does.
 */
void Node_ReleaseRetainedImageSlot(s32 i) {
    struct FrontendTextureTimerEntry *resource;

    resource = (struct FrontendTextureTimerEntry *)(i * 8 + (s32)g_frontendResourceTextureTimers);
    if (resource->id != -1) {
        if (resource->retained > 0) {
            resource->retained--;
        } else {
            if (g_frontendResourceTextures[i].flags & 1) {
                Image_ReleaseImage((struct OwnedImage *)g_frontendResourceTextures[i].imageHandle);
                g_frontendResourceTextures[i].flags &= ~1;
            }
            g_frontendResourceTextureTimers[i].id = 0;
        }
    }
}

/* Returns the signed byte at offset 0x9 of entry j in the 8-byte entries that begin record i of
   the font table g_frontendResourceState.Font (1180-byte records). */
/**
 * Looks up the height of one glyph.
 * @behavior Reads the font's glyph metrics only.
 * @param entry glyph number, the character code minus 32; only the low 8 bits are used and it SHOULD be below 96.
 * @param index font index.
 * @return height in pixels.
 */
signed char Node_GetFontCharacterHeight(int entry, int index) {
    return g_frontendResourceState.Font[index].CharInfo[(unsigned char)entry].height;
}

/* Returns the signed byte at offset 0xA of entry j in the 8-byte entries that begin record i of
   the font table g_frontendResourceState.Font (1180-byte records). */
/**
 * Looks up the physical width of one glyph, which is distinct from the advance width used to measure text.
 * @behavior Reads the font's glyph metrics only.
 * @param entry glyph number, the character code minus 32; only the low 8 bits are used and it SHOULD be below 96.
 * @param index font index.
 * @return physical width in pixels.
 */
signed char Node_GetFontCharacterPhysicalWidth(int entry, int index) {
    return g_frontendResourceState.Font[index].CharInfo[(unsigned char)entry].PhysicalWidth;
}

/* Returns the halfword at offset 0xE of the object held at offset 0x48C of record i in the
   font table g_frontendResourceState.Font (1180-byte records); Node_GetFontLetterSpacing reads offset 0x10 of the same
   object. */
/**
 * Looks up how many bitmap sets a font has.
 * @behavior Reads the font table only.
 * @param index font index.
 * @return bitmap count.
 */
short Node_GetFontBitmapCount(int index) {
    return g_frontendResourceState.Font[index].TableEntry->bitmapCount;
}

/**
 * Looks up the extra pixels a font places between adjacent characters.
 * @behavior Reads the font table only.
 * @param index font index.
 * @return letter spacing in pixels.
 */
short Node_GetFontLetterSpacing(int index) {
    return g_frontendResourceState.Font[index].TableEntry->letterSpacing;
}

/**
 * Looks up the vertical adjustment applied when text is drawn in a font.
 * @behavior Reads the font table only.
 * @param index font index.
 * @return vertical offset in pixels.
 */
short Node_GetFontVerticalOffset(int index) {
    return g_frontendResourceState.Font[index].TableEntry->verticalOffset;
}

/**
 * Looks up the distance between text lines in a font.
 * @behavior Reads the font table only.
 * @param index font index.
 * @return line height in pixels.
 */
short Node_GetFontLineHeight(int index) {
    return g_frontendResourceState.Font[index].TableEntry->lineHeight;
}

/**
 * Constant stub that always reports success.
 * @behavior Changes nothing.
 * @return always 1.
 */
int Node_ReturnConstantOne(void) {
    return 1;
}

/**
 * Constant stub that always reports success.
 * @behavior Changes nothing.
 * @return always 1.
 */
int Node_ReturnUnitValue(void) {
    return 1;
}

/**
 * Unloads the bitmaps and glyph images of every font in the archive.
 * @behavior Releases each font's glyph images and bitmap buffer. Does nothing while resources are set never to
 *     free.
 */
void Node_ReleaseAllChunkImages(void) {
    int i;

    if (g_frontendResourceState.NeverFreeResources != 1) {
        for (i = 0; i < g_frontendResourceState.NFonts; i++) {
            Node_ReleaseChunkImages(i);
        }
    }
}

/* This global holds a heap address rather than a static one, so it is a pointer variable and not an array base.
   The words it returns are not word aligned, so the element type is a pointer to bytes. */
/**
 * Fetches a localized string of the currently loaded language.
 * @behavior Reads the string pointer table only.
 * @param index string number; not range checked.
 * @return pointer into the string buffer, valid until another language is loaded or the archive closes.
 */
char *Node_GetStringByIndex(s32 index) {
    return g_frontendResourceState.StringTable[index];
}

/**
 * Reports the number of languages in the open archive.
 * @behavior Reads the resource state only.
 * @return language count.
 */
s16 Node_GetResourceLanguageCount(void) {
    return g_frontendResourceState.NLanguages;
}

/**
 * Guarded form of the language string load for archives that carry text.
 * @behavior Calls Node_LoadLanguageStrings unless the language count is 0.
 * @param languageIndex language number, below the language count.
 */
void Node_LoadLanguageStringsIfAny(s32 languageIndex) {
    if (g_frontendResourceState.NLanguages != 0) {
        Node_LoadLanguageStrings(languageIndex);
    }
}

/* Returns the third word of the 12-byte screen record selected by the index: a pointer that may be absent.
   The index stays inside the bound that Node_IsValidScreenIndex_NodeConfigurescrolledtablecell checks
   against g_frontendResourceScreenCount, so this is an accessor over the same table. */
/**
 * Fetches the loaded widget tree of a screen.
 * @behavior Reads the screen table only and never loads.
 * @param index screen number; not range checked.
 * @return the screen data, or null when it is not resident.
 */
void *Node_GetScreenData(s32 index) {
    return g_frontendResourceState.Screen[index].data;
}

/* Returns whether an index lies inside the table bound g_frontendResourceScreenCount, from zero up to but not
   including it. */
/**
 * Range checks a screen number against the open archive.
 * @behavior Changes nothing.
 * @param index screen number.
 * @return 1 when 0 <= index < screen count, otherwise 0.
 */
s32 Node_IsValidScreenIndex(s32 index) {
    if (index >= 0 && index < g_frontendResourceState.NScreens) {
        return 1;
    }
    return 0;
}

/**
 * Drops a reference on a screen and frees it when the last one goes.
 * @behavior Lowers the screen's reference count. At zero, frees the resident data and, in resident mode, its
 *     pristine copy.
 * @param i screen number; not range checked. Each call MUST match an earlier Node_AcquireArchiveEntry.
 */
void Node_ReleaseReferencedBuffer(s32 i) {
    g_frontendResourceState.RefCount[i]--;
    if (g_frontendResourceState.Screen[i].data != 0 && g_frontendResourceState.RefCount[i] == 0) {
        Cache_FreeMemory(g_frontendResourceState.Screen[i].data);
        if (g_frontendArchiveResident != 0 && g_frontendResourceState.ScreenOriginal != 0 &&
            g_frontendResourceState.ScreenOriginal[i].data != 0) {
            Cache_FreeMemory(g_frontendResourceState.ScreenOriginal[i].data);
        }
        g_frontendResourceState.Screen[i].data = 0;
    }
}

/* Clears the block g_frontendResourceState through XPlus_FillBytes, sets g_frontendWidgetStateChanged and clears
   g_frontendArchiveResident. */
/**
 * Puts the resource subsystem into its empty starting state.
 * @behavior Zeroes the resource state without freeing anything, sets the widget state changed flag and turns
 *     resident mode off.
 */
void Node_InitializeResourceState(void) {
    XPlus_FillBytes(&g_frontendResourceState, 0, sizeof(g_frontendResourceState));
    g_frontendWidgetStateChanged = 1;
    g_frontendArchiveResident = 0;
}

/**
 * Lowers the flag that Node_InitializeResourceState raises.
 * @behavior Clears the frontend widget state changed flag.
 */
void Node_ClearResourceInitializationFlag(void) {
    g_frontendWidgetStateChanged = 0;
}

/**
 * Selects whether pristine copies of screens are kept beside the live ones.
 * @behavior Stores the resident mode flag that later archive opens, loads and releases test.
 * @param value nonzero keeps pristine copies.
 * @note It SHOULD be set before Node_OpenResourceArchive, which allocates the table of copies only in resident
 *     mode.
 */
void Node_SetSecondaryBufferMode(s32 value) {
    g_frontendArchiveResident = value;
}

/**
 * Preloads the whole archive into memory and stops it from being evicted.
 * @behavior Turns on never free mode, acquires every screen, loads and pins every texture and loads the bitmaps of
 *     every font.
 */
void Node_AcquireAllResourceTextures(void) {
    s32 i;

    g_frontendResourceState.NeverFreeResources = 1;
    for (i = 0; i < g_frontendResourceState.NScreens; i++) {
        Node_AcquireArchiveEntry(i);
    }
    for (i = 0; i < g_frontendResourceTextureCount.count; i++) {
        Node_GetImageTexture(i, 2);
    }
    for (i = 0; i < g_frontendResourceState.NFonts; i++) {
        Node_GetBankTileTexture(0, i, 0);
    }
}

/**
 * Exposes a font record for reading its glyph metrics.
 * @behavior Changes nothing.
 * @param index font index; not range checked.
 * @return pointer to the font's record.
 */
GlyphBuffer *Node_GetGlyphBuffer(s32 index) {
    return (GlyphBuffer *)&g_frontendResourceState.Font[index];
}

/**
 * Frees cached textures that nothing holds, without waiting for them to expire.
 * @behavior Releases every loaded texture that is neither pinned nor held.
 */
void Node_ReleaseUnretainedTextureEntries(void) {
    s32 i;
    s32 invalid;
    s32 offset;
    struct FrontendTextureTimerEntry *resource;

    i = 0;
    if (g_frontendResourceTextureCount.count > 0) {
        invalid = -1;
        offset = 0;
        do {
            if (((ArchiveTextureEntry *)(offset + (s32)g_frontendResourceTextures))->flags & 1) {
                resource = g_frontendResourceTextureTimers + i;
                if (resource->id != invalid && resource->retained == 0) {
                    Node_ReleaseRetainedImageSlot(i);
                }
            }
            offset += 28;
        } while (++i < g_frontendResourceTextureCount.count);
    }
}

/* Loads or unloads the images of a widget subtree: visits the later siblings when asked and the
   children, then for an image widget (type 3) loads its image through Node_GetImageTexture_NodeConfigurescrolledtablecell or unloads it
   through Node_ReleaseRetainedImageSlot, and for a button (type 8) visits its normal, pressed and highlighted
   variants without their siblings; type 4 widgets and other types have nothing to do. */
/**
 * Takes or drops texture holds for all images under a widget, so a screen's graphics stay resident while it is
 * shown.
 * @behavior Image widgets (kind 3) load their texture with a hold or release it. Button widgets (kind 8) apply the
 *     change to their three state images. Recurses through children and, when asked, siblings.
 * @param widget root of the subtree; MAY be null.
 * @param load nonzero takes holds, zero releases them.
 * @param siblings nonzero also visits next siblings, at every level of the subtree.
 * @note With siblings zero only the chain of first children is visited.
 */
void Node_UpdateWidgetTextureRetention(Widget *widget, s32 load, s32 siblings) {
    if (widget == 0) {
        return;
    }
    if (widget->next != 0 && siblings != 0) {
        Node_UpdateWidgetTextureRetention(widget->next, load, siblings);
    }
    if (widget->child != 0) {
        Node_UpdateWidgetTextureRetention(widget->child, load, siblings);
    }
    switch (widget->kind) {
        case 4:
            break;
        case 3:
            if (load != 0) {
                Node_GetImageTexture(widget->links[0], 3);
            } else {
                Node_ReleaseRetainedImageSlot(widget->links[0]);
            }
            break;
        case 8:
            if (widget->links[0] != 0) {
                Node_UpdateWidgetTextureRetention(widget->links[0], load, 0);
            }
            if (widget->links[2] != 0) {
                Node_UpdateWidgetTextureRetention(widget->links[2], load, 0);
            }
            if (widget->links[1] != 0) {
                Node_UpdateWidgetTextureRetention(widget->links[1], load, 0);
            }
            break;
    }
}

/**
 * Restores a list's cursor to its allowed range and scrolls so that it is on screen.
 * @behavior Clamps both cursor axes between their minimum and maximum, then moves each scroll position until the
 *     cursor lies inside the visible body, the visible size less the minimum.
 * @param list list widget whose cursor and scroll are updated.
 * @note The upper clamp allows a cursor equal to the maximum, one past the last index that cursor movement
 *     reaches.
 */
void Node_ClampListCursorAndScroll(MenuWidget *list) {
    if (list->rowCount < list->selectedRow) {
        list->selectedRow = list->rowCount;
    }
    if (list->columnCount < list->selectedColumn) {
        list->selectedColumn = list->columnCount;
    }
    if (list->selectedRow < list->minimumRow) {
        list->selectedRow = list->minimumRow;
    }
    if (list->selectedColumn < list->minimumColumn) {
        list->selectedColumn = list->minimumColumn;
    }
    if (list->selectedRow - list->initialRow >= list->cellHeight - list->minimumRow) {
        list->initialRow = list->selectedRow - (list->cellHeight - list->minimumRow) + 1;
    }
    if (list->selectedColumn - list->initialColumn >= list->cellWidth - list->minimumColumn) {
        list->initialColumn = list->selectedColumn - (list->cellWidth - list->minimumColumn) + 1;
    }
    if (list->selectedRow < list->initialRow) {
        list->initialRow = list->selectedRow;
    }
    if (list->selectedColumn < list->initialColumn) {
        list->initialColumn = list->selectedColumn;
    }
}

/* Lays out cell (row, col) of a scrolling table: copies the table's cell template, picks the header
   colours for header rows and columns and the body colours otherwise (mapping body positions past
   the headers onto the scrolled contents), offsets the cell by the widths and heights of the
   columns and rows before it (repeating the last header size beyond the headers), sets its size
   from its own column and row, points it at the content entry and gives the selected entry its
   highlight colours. */
/**
 * Lays out one visible cell of a scrolling table as a text widget, keeping header rows and columns fixed while the
 * body scrolls.
 * @behavior Copies the table layout into cell, picks header or body fonts, maps the position to a content entry,
 *     sets its offset and size from the width and height arrays and applies the selected fonts to the selected
 *     entry.
 * @param table table widget.
 * @param cell text widget to fill.
 * @param row visible row, counting header rows.
 * @param col visible column, counting header columns.
 * @hazard Body cells take their size from the last header entry, so both header counts MUST be at least 1.
 */
void Node_ConfigureScrolledTableCell(sm_dllistbox *table, sm_dltext *cell, u32 row, u32 col) {
    s32 lastCol;
    s32 lastRow;
    u32 entryCol;
    u32 entryRow;
    s32 x;
    s32 y;
    s32 n;
    s32 i;

    cell->Hdr = table->layout;
    cell->Font = table->fg;
    cell->FontClut = table->bg;
    if (col < table->headerCols) {
        entryCol = col;
        cell->Font = table->headerFg;
        cell->FontClut = table->headerBg;
        lastCol = -1;
        if (col != 0) {
            lastCol = col - 1;
        }
    } else {
        lastCol = -1;
        entryCol = col - table->headerCols + table->colScroll;
        if (table->headerCols != 0) {
            lastCol = col;
        }
    }
    if (row < table->headerRows) {
        entryRow = row;
        cell->Font = table->headerFg;
        cell->FontClut = table->headerBg;
        lastRow = -1;
        if (row != 0) {
            lastRow = row - 1;
        }
    } else {
        lastRow = -1;
        entryRow = row - table->headerRows + table->rowScroll;
        if (table->headerRows != 0) {
            lastRow = row;
        }
    }
    x = 0;
    y = 0;
    n = lastCol;
    if (table->headerCols < lastCol) {
        n = table->headerCols;
    }
    if (lastCol != -1) {
        for (i = 0; i < n; i++) {
            x += table->widths[i];
        }
    }
    n = lastRow;
    if (table->headerRows < lastRow) {
        n = table->headerRows;
    }
    if (lastRow != -1) {
        for (i = 0; i < n; i++) {
            y += table->heights[i];
        }
    }
    if (table->headerCols < lastCol) {
        x += (lastCol - table->headerCols) * table->widths[table->headerCols - 1];
    }
    if (table->headerRows < lastRow) {
        y += (lastRow - table->headerRows) * table->heights[table->headerRows - 1];
    }
    if (col < table->headerCols) {
        cell->Hdr.width = table->widths[col];
    } else {
        cell->Hdr.width = table->widths[table->headerCols - 1];
    }
    if (row < table->headerRows) {
        cell->Hdr.height = table->heights[row];
    } else {
        cell->Hdr.height = table->heights[table->headerRows - 1];
    }
    cell->pString = table->contents[(entryRow * table->columns + entryCol) * 2];
    if (entryRow == table->selectedRow && entryCol == table->selectedCol) {
        cell->FontHighlighted = table->selectedFg;
        cell->FontHighlightedClut = table->selectedBg;
    } else {
        cell->FontHighlighted = cell->Font;
        cell->FontHighlightedClut = cell->FontClut;
    }
    cell->Hdr.x += x;
    cell->Hdr.y += y;
}

/**
 * Forwards an event of the grid list widget to its handler.
 * @behavior Scans the handler table for the first row with this event whose kind is the widget's resource id or
 *     the 30000 wildcard, and calls it with all five arguments.
 * @param widget widget the event targets.
 * @param eventId event code.
 * @param eventData0 first event argument.
 * @param eventData1 second event argument.
 * @param eventData2 third event argument.
 * @return the handler's result, or 0 when no row matches.
 */
s32 Node_DispatchTypedWidgetEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    char *entry;
    s32 offset;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;

    if (g_typedWidgetEventHandlers != 0) {
        wildcard = 30000;
        entry = (char *)&g_typedWidgetEventHandlers;
        offset = 0;
        do {
            if ((*(s32 *) (((char *) (&s_typeText)) + offset)) == eventId) {
                actor_kind = ((struct MenuWidget *) ((char *) widget))->resource;
                table_kind = (*(s32 *) (((char *) (&g_typedWidgetEventActorKinds)) + offset));
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*(WidgetEventHandler *)entry)(widget, eventId, eventData0, eventData1, eventData2);
                }
            }
            entry += sizeof(ResidentEventHandlerEntry);
            offset += 12;
        } while (*(WidgetEventHandler *)entry != 0);
    }
    return 0;
}

/* unit NODE_CREATEGRIDLISTFROMWIDGET.CPP */
/* Looks up the entry with the given identifier among the list Node_GetScreenData returns for what GetMenuScreenOwner returns, through Node_FindWidgetByResourceId, and stores two words into the eight-byte cell at the given row and column of its cell table, whose row width is the grid's column count. */
/**
 * Renders the visible cells of a grid list.
 * @behavior Lays out each visible row and column in a temporary text widget and draws it.
 * @param gridList grid list widget.
 * @param style draw context passed by value.
 */
void Node_DrawGridListCells(sm_dllistbox *gridList, sm_dldc style) {
    sm_dllistbox *list = gridList;
    UnitMtx cell;
    u32 column;
    u32 row;

    for (column = 0; column < list->visibleRows; column++) {
        for (row = 0; row < list->visibleColumns; row++) {
            Node_ConfigureScrolledTableCell(list, &cell, column, row);
            Widget_DrawTextWidget((TextWidget *)&cell, style);
        }
    }
}

/**
 * Turns a placeholder widget of the current screen into an empty grid list.
 * @behavior Allocates a widget of kind 11 and a zeroed cell table of 8 bytes per entry, copies the source widget's
 *     header and repoints the screen's tree links to the new widget.
 * @param widgetResourceId resource id of the widget to replace; it MUST exist on the current screen.
 * @param cellWidth number of rows visible at once, headers included.
 * @param cellHeight number of columns visible at once, headers included.
 * @param columnCount number of content rows.
 * @param rowCount number of content columns.
 * @param initialColumn number of header rows, also the starting cursor and scroll row.
 * @param initialRow number of header columns, also the starting cursor and scroll column.
 * @return always 1, not the new widget.
 * @hazard Neither the widget lookup nor the allocations are checked for null.
 */
s32 Node_CreateGridListFromWidget(s32 widgetResourceId, u8 cellWidth, u8 cellHeight, u8 columnCount, u8 rowCount, u8 initialColumn, u8 initialRow) {
    MenuWidget *source;
    s32 context;
    MenuWidget *result;
    s32 size;
    void *cells;

    source = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), widgetResourceId & 0xFFFF);
    context = Node_GetScreenData(GetMenuScreenOwner());
    result = Cache_AllocateMemory(96);
    XPlus_FillBytes(result, 0, 96);
    *(Header44 *)result = *(Header44 *)source;
    result->kind = 11;
    result->rowCount = rowCount;
    result->columnCount = columnCount;
    result->cellHeight = cellHeight;
    result->cellWidth = cellWidth;
    result->minimumRow = initialRow;
    result->minimumColumn = initialColumn;
    result->initialRow = initialRow;
    result->initialColumn = initialColumn;
    result->selectedRow = initialRow;
    result->selectedColumn = initialColumn;
    size = columnCount * rowCount * 8;
    cells = Cache_AllocateMemory(size);
    result->cells = cells;
    XPlus_FillBytes(cells, 0, size);
    Node_ReplaceWidgetLinks((NodeFrontendReplaceWidgetLinks *)context, 0,
                            (NodeFrontendReplaceWidgetLinks *)source,
                            (NodeFrontendReplaceWidgetLinks *)result);
    return 1;
}

/**
 * Fills one content entry of a grid list on the current screen.
 * @behavior Writes the pair at row times column count plus column. The first word is the string the cell draws.
 * @param identifier resource id of the grid list; low 16 bits used.
 * @param row content row; not range checked.
 * @param column content column; not range checked.
 * @param first string address for the cell.
 * @param second second word stored beside it, which cell layout does not read.
 */
void Node_SetGridCellValues(s32 identifier, s32 row, s32 column, s32 first, s32 second) {
    sm_dllistbox *entry = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), (u16)identifier);

    ((struct IntPair *)entry->contents)[row * entry->columns + column].first = first;
    ((struct IntPair *)entry->contents)[row * entry->columns + column].second = second;
}

/**
 * Reads back one content entry of a grid list on the current screen.
 * @behavior Copies the pair at row times column count plus column to the outputs.
 * @param identifier resource id of the grid list; low 16 bits used.
 * @param row content row; not range checked.
 * @param column content column; not range checked.
 * @param[out] first receives the first word.
 * @param[out] second receives the second word.
 */
void Node_GetGridCellValues(s32 identifier, s32 row, s32 column, s32 *first, s32 *second) {
    sm_dllistbox *entry = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), (u16)identifier);

    *first = ((struct IntPair *)entry->contents)[row * entry->columns + column].first;
    *second = ((struct IntPair *)entry->contents)[row * entry->columns + column].second;
}

/**
 * Chooses the fonts a grid list uses for its header, body and selected cells.
 * @behavior Stores the three font numbers in the grid list on the current screen.
 * @param identifier resource id of the grid list; low 16 bits used.
 * @param first font of header cells.
 * @param second font of body cells.
 * @param third font of the selected cell.
 */
void Node_SetGridForegroundColors(s32 identifier, s32 first, s32 second, s32 third) {
    u8 *entry = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), (u16)identifier);

    entry[84] = second;
    entry[86] = third;
    entry[82] = first;
}

/**
 * Chooses the font palettes a grid list uses for its header, body and selected cells.
 * @behavior Stores the three palette numbers in the grid list on the current screen.
 * @param identifier resource id of the grid list; low 16 bits used.
 * @param first palette of header cells.
 * @param second palette of body cells.
 * @param third palette of the selected cell.
 */
void Node_SetGridBackgroundColors(s32 identifier, s32 first, s32 second, s32 third) {
    u8 *entry = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), (u16)identifier);

    entry[85] = second;
    entry[87] = third;
    entry[83] = first;
}

/**
 * Gives a grid list on the current screen the column widths and row heights of its cells.
 * @behavior Stores the two array addresses without copying them.
 * @param identifier resource id of the grid list; low 16 bits used.
 * @param first address of the column width array, one word each.
 * @param second address of the row height array, one word each.
 * @note Both arrays MUST outlive the grid list.
 */
void Node_SetGridDimensionArrays(s32 identifier, s32 first, s32 second) {
    struct sm_dllistbox *entry = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), (u16)identifier);

    entry->heights = (s32 *)second;
    entry->widths = (s32 *)first;
}

/**
 * Reports the cursor position of a grid list on the current screen.
 * @behavior Copies the cursor row and column to the outputs.
 * @param identifier resource id of the grid list; low 16 bits used.
 * @param[out] first receives the cursor row.
 * @param[out] second receives the cursor column.
 */
void Node_GetGridSelection(s32 identifier, s32 *first, s32 *second) {
    struct MenuWidget *entry = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), (u16)identifier);

    *first = entry->selectedColumn;
    *second = entry->selectedRow;
}

/**
 * Input handler that moves a grid cursor up one row.
 * @behavior Steps the cursor back when allowed and above the minimum row, then clamps and scrolls the list and
 *     marks the menu event handled.
 * @param list grid list widget.
 * @param second unused event code.
 * @param third unused event argument.
 * @param active nonzero permits the move.
 * @return always 0.
 */
s32 Node_SelectPreviousGridRow(MenuWidget *list, void *second, void *third, s32 active) {
    s32 row = list->selectedColumn;

    if (active && list->minimumColumn < row) {
        list->selectedColumn = row - 1;
    }
    Node_ClampListCursorAndScroll(list);
    MarkMenuEventHandled();
    return 0;
}

/**
 * Input handler that moves a grid cursor down one row.
 * @behavior Advances the cursor when allowed and below the last row, then clamps and scrolls the list and marks
 *     the menu event handled.
 * @param list grid list widget.
 * @param second unused event code.
 * @param third unused event argument.
 * @param active nonzero permits the move.
 * @return always 0.
 */
s32 Node_SelectNextGridRow(MenuWidget *list, void *second, void *third, s32 active) {
    u8 row = list->selectedColumn;

    if (active && row < list->columnCount - 1) {
        list->selectedColumn = row + 1;
    }
    Node_ClampListCursorAndScroll(list);
    MarkMenuEventHandled();
    return 0;
}

/**
 * Input handler that moves a grid cursor left one column.
 * @behavior Steps the cursor back when allowed and above the minimum column, then clamps and scrolls the list and
 *     marks the menu event handled.
 * @param list grid list widget.
 * @param second unused event code.
 * @param third unused event argument.
 * @param active nonzero permits the move.
 * @return always 0.
 */
s32 Node_SelectPreviousGridColumn(MenuWidget *list, void *second, void *third, s32 active) {
    s32 column = list->selectedRow;

    if (active && list->minimumRow < column) {
        list->selectedRow = column - 1;
    }
    Node_ClampListCursorAndScroll(list);
    MarkMenuEventHandled();
    return 0;
}

/**
 * Input handler that moves a grid cursor right one column.
 * @behavior Advances the cursor when allowed and below the last column, then clamps and scrolls the list and marks
 *     the menu event handled.
 * @param list grid list widget.
 * @param second unused event code.
 * @param third unused event argument.
 * @param active nonzero permits the move.
 * @return always 0.
 */
s32 Node_SelectNextGridColumn(MenuWidget *list, void *second, void *third, s32 active) {
    u8 column = list->selectedRow;

    if (active && column < list->rowCount - 1) {
        list->selectedRow = column + 1;
    }
    Node_ClampListCursorAndScroll(list);
    MarkMenuEventHandled();
    return 0;
}

/**
 * Releases the memory of a grid list widget.
 * @behavior Frees the cell table when present, then the widget itself. Tree links are not updated.
 * @param object grid list to free; it MUST NOT be used afterwards.
 * @return always 0.
 */
s32 Node_DestroyGridList(struct sm_dllistbox *object) {
    struct sm_dllistbox *self = object;

    if (object->contents != 0) {
        Cache_FreeMemory(object->contents);
    }
    Cache_FreeMemory(self);
    return 0;
}

/* unit NODE_RESOURCE_AND_COLLISION_LINK_DATA.CPP */
#if defined(VERSION_EU_X)
/* The collision setup table CCollision_Initialize hands to CCollision_ApplySetupTable (through its KUSEG alias
 * g_collisionSetupTableResource): one row per collision info, ended by an empty row. */
/* ROM row targets use byte offsets: secondary slots 1/2/3/5/0/6/4 and
 * supporting-platform slots 1/4/3/2/0 are spaced 0x20 bytes apart. */
CCollisionSetup_t g_collisionSetupTable[36] = {
    { (CCollisionInfo2_t *)((char *)&g_secondaryCollisionContext + 0x20), 0x3C5729, 5, 2, 2, -2303.9998f, 0.0f, 0.7f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_supportingPlatformCollisionQuery + 0x20), 0x3C552B, 5, 2, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_collisionSurfaceExcludedFromTrace + 0x20), 0x3C5529, 2, 2, 2, -2100.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_particleOwnerEffectFlags + 0x8), 0x3C5729, 5, 2, 2, -2303.9998f, 0.0f, 0.7f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_supportingPlatformCollisionQuery + 0x80), 0x3C5729, 5, 2, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_pagerPageCounters + 0x10), 0x3C5D29, 5, 2, 2, -69.119995f, 0.0f, 0.0f, 0.0f, 0.08f },
    { (CCollisionInfo2_t *)((char *)&g_collisionSurfaceExcludedFromTrace + 0x40), 0x3C5529, 5, 2, 2, 0.0f, 0.0f, 0.9f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_globalGameplayFlags, 0x2C5729, 5, 2, 2, -2303.9998f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_portalDefaultCollisionQuery + 0x20), 0x3C5729, 5, 2, 2, -2303.9998f, 0.0f, 0.7f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_playerCollisionProbe + 0x40), 0x3C5309, 5, 6, 2, -2303.9998f, 0.3f, 0.7f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_supportingPlatformCollisionQuery + 0x60), 0x3C5729, 0, 0, 2, -2303.9998f, 0.0f, 0.7f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_particleOwnerEffectFlags + 0x28), 0x3C5308, 5, 3, 2, -2303.9998f, 0.3f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_playerCollisionProbe + 0x20), 0x3C5308, 5, 3, 2, -2303.9998f, 0.3f, 0.7f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_secondaryCollisionContext + 0x40), 0x3C5108, 5, 2, 2, 0.0f, 0.3f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_supportingPlatformCollisionQuery + 0x40), 0x3C5109, 5, 2, 2, 0.0f, 0.3f, 0.7f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_playerCollisionProbe + 0x60), 0x3C5309, 5, 6, 2, -2303.9998f, 0.3f, 0.7f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_secondaryCollisionContext + 0x60), 0x3C5108, 5, 2, 2, 0.0f, 0.3f, 0.7f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_secondaryCollisionContext + 0xA0), 0x344108, 0, 3, 3, -1235.4816f, 0.5f, 0.25f, 0.0f, 0.25f },
    { (CCollisionInfo2_t *)&g_effectRenderDefaults, 0x110108, 1, 3, 3, -4941.9263f, 0.7083334f, 0.1f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_secondaryCollisionContext, 0x345309, 0, 3, 3, -1535.9999f, 0.6f, 1.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_primaryCollisionContext, 0x305109, 0, 3, 3, 0.0f, 0.6f, 1.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_secondaryCollisionContext + 0xC0), 0x10, 0, 0, 0, 0.0f, 0.3f, 0.7f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_portalAlternateCollisionQuery, 0x0, 0, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_portalNoModelFlagCollisionQuery, 0x0, 0, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_portalModeCollisionQuery, 0x0, 0, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_portalDefaultCollisionQuery, 0x0, 0, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_particleCollisionProbeResult, 0x1C000, 1, 1, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_playerCollisionProbe, 0x204408, 1, 1, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_defaultProbeMotionSettings, 0x1C000, 1, 1, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_collisionNoDetachSettingsAlternate, 0x0, 0, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_collisionSurfaceExcludedFromTrace, 0x0, 0, 2, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_effectRenderDefaults + 0x20), 0x341508, 2, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_defaultActorCollisionInfo, 0x141508, 2, 2, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)((char *)&g_secondaryCollisionContext + 0x80), 0x101508, 1, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { (CCollisionInfo2_t *)&g_supportingPlatformCollisionQuery, 0x105529, 5, 1, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0 },
};
#endif
